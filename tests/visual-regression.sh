#!/bin/sh
set -eu

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$script_dir"

mode=${1:-check}
if [ "$#" -gt 1 ] || { [ "$mode" != check ] && [ "$mode" != --record-baseline ]; }; then
	echo "usage: $0 [--record-baseline]" >&2
	exit 2
fi

app=${FOXTROTGPS_APP:-../src/foxtrotgps}
baseline_dir=visual-baseline
tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT HUP INT TERM

for tool in xvfb-run xdotool import compare glib-compile-schemas gsettings; do
	if ! command -v "$tool" >/dev/null 2>&1; then
		echo "visual regression requires $tool" >&2
		exit 2
	fi
done

if [ ! -x "$app" ]; then
	echo "application executable not found: $app" >&2
	exit 2
fi

mkdir -p "$tmpdir/home" "$tmpdir/config" "$tmpdir/schemas" "$tmpdir/tracks"
cp ../data/org.foxtrotgps.gschema.xml "$tmpdir/schemas/"
glib-compile-schemas "$tmpdir/schemas"

cat >"$tmpdir/tracks/visual-test.gpx" <<'GPX'
<?xml version="1.0" encoding="UTF-8"?>
<gpx version="1.1" creator="FoxtrotGPS visual regression"
     xmlns="http://www.topografix.com/GPX/1/1">
  <trk>
    <name>Visual test track</name>
    <trkseg>
      <trkpt lat="47.3769" lon="8.5417"><ele>408</ele></trkpt>
      <trkpt lat="47.3775" lon="8.5430"><ele>410</ele></trkpt>
    </trkseg>
  </trk>
</gpx>
GPX

capture_case()
{
	case_name=$1
	capture="$tmpdir/$case_name.png"

	xvfb-run -a -s "-screen 0 1024x768x24 -dpi 96 -nolisten tcp" sh -c '
		set -eu
		export HOME="$1/home"
		export XDG_CONFIG_HOME="$1/config"
		export GSETTINGS_SCHEMA_DIR="$1/schemas"
		export GSETTINGS_BACKEND=keyfile
		export LC_ALL=C.UTF-8
		export TZ=UTC
		export GDK_SCALE=1
		export GDK_DPI_SCALE=1
		gsettings set org.foxtrotgps auto-download false
		gsettings set org.foxtrotgps track-dir "$1/tracks/"

		case "$3" in
			main-window)
				"$2" --gui=../data/foxtrotgps.glade >"$1/app.log" 2>&1 &
				app_pid=$!
				sleep 5
				;;
			poi-add)
				"$2" --gui=../data/foxtrotgps.glade >"$1/app.log" 2>&1 &
				app_pid=$!
				sleep 3
				xdotool mousemove --sync 260 200 click 3
				sleep 1
				xdotool key Home
				i=0
				while [ "$i" -lt 6 ]; do
					xdotool key Down
					i=$((i + 1))
				done
				xdotool key Right
				sleep 1
				xdotool key Return
				sleep 3
				xdotool search --onlyvisible --name "Add POI" >/dev/null
				xdotool mousemove --sync 150 248 click 1
				xdotool type --clearmodifiers "Visual test POI"
				;;
			track-list)
				./test-ui-resources --track-list "$1/tracks/visual-test.gpx" >"$1/app.log" 2>&1 &
				app_pid=$!
				sleep 3
				xdotool search --onlyvisible --name "Load track" >/dev/null
				;;
			*)
				echo "unknown screenshot case: $3" >&2
				exit 2
				;;
		esac

		if ! kill -0 "$app_pid" 2>/dev/null; then
			cat "$1/app.log" >&2
			exit 1
		fi

		import -window root "$4"
		if [ "$3" = poi-add ]; then
			xdotool mousemove --sync 52 439 click 1
			sleep 1
			if xdotool search --onlyvisible --name "Add POI" >/dev/null 2>&1; then
				echo "Add POI dialog did not close after Cancel" >&2
				exit 1
			fi
		fi
		kill "$app_pid" 2>/dev/null || true
		wait "$app_pid" 2>/dev/null || true
	' sh "$tmpdir" "$app" "$case_name" "$capture"

	if [ "$mode" = --record-baseline ]; then
		mkdir -p "$baseline_dir"
		cp "$capture" "$baseline_dir/$case_name.png"
		echo "Recorded $baseline_dir/$case_name.png"
		return
	fi

	expected="$baseline_dir/$case_name.png"
	if [ ! -f "$expected" ]; then
		echo "visual baseline missing: $expected" >&2
		echo "create it with: $0 --record-baseline" >&2
		return 1
	fi

	if compare -metric AE "$expected" "$capture" null: 2>"$tmpdir/$case_name.diff"; then
		echo "Visual regression passed: $case_name"
	else
		echo "Visual regression failed: $case_name differs from baseline" >&2
		cat "$tmpdir/$case_name.diff" >&2
		return 1
	fi
}

capture_case main-window
capture_case poi-add
capture_case track-list
