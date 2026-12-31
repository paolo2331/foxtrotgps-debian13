#!/bin/sh
set -eu

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$script_dir/.." && pwd)
app=${FOXTROTGPS_APP:-"$repo_dir/src/foxtrotgps"}
tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT HUP INT TERM

for tool in xvfb-run xdotool import compare glib-compile-schemas gsettings; do
	if ! command -v "$tool" >/dev/null 2>&1; then
		echo "track-open regression requires $tool" >&2
		exit 2
	fi
done

if [ ! -x "$app" ]; then
	echo "application executable not found: $app" >&2
	exit 2
fi

mkdir -p "$tmpdir/home" "$tmpdir/config" "$tmpdir/schemas" "$tmpdir/tracks"
cp "$repo_dir/data/org.foxtrotgps.gschema.xml" "$tmpdir/schemas/"
glib-compile-schemas "$tmpdir/schemas"

cat >"$tmpdir/tracks/track-open-test.gpx" <<'GPX'
<?xml version="1.0" encoding="UTF-8"?>
<gpx version="1.1" creator="FoxtrotGPS track-open regression"
     xmlns="http://www.topografix.com/GPX/1/1">
  <trk>
    <name>Track open test</name>
    <trkseg>
      <trkpt lat="47.3769" lon="8.5417"><ele>408</ele></trkpt>
      <trkpt lat="47.3775" lon="8.5430"><ele>410</ele></trkpt>
    </trkseg>
  </trk>
</gpx>
GPX

xvfb-run -a -s "-screen 0 1024x768x24 -dpi 96 -nolisten tcp" sh -c '
	set -eu
	export HOME="$1/home"
	export XDG_CONFIG_HOME="$1/config"
	export GSETTINGS_SCHEMA_DIR="$1/schemas"
	export GSETTINGS_BACKEND=keyfile
	export LC_ALL=C.UTF-8
	export TZ=UTC

	gsettings set org.foxtrotgps auto-download false
	gsettings set org.foxtrotgps track-dir "$1/tracks/"

	"$2" --gui="$3/data/foxtrotgps.ui" >"$1/app.log" 2>&1 &
	app_pid=$!
	cleanup()
	{
		kill "$app_pid" 2>/dev/null || true
		wait "$app_pid" 2>/dev/null || true
	}
	trap cleanup EXIT HUP INT TERM

	sleep 3
	if ! kill -0 "$app_pid" 2>/dev/null; then
		cat "$1/app.log" >&2
		exit 1
	fi

	main_window=$(xdotool search --onlyvisible --name "^FoxtrotGPS$" | head -n 1)
	import -window "$main_window" "$1/before.png"
	xdotool windowfocus --sync "$main_window"
	xdotool key ctrl+t
	sleep 1

	track_window=$(xdotool search --onlyvisible --name "^Load track" | head -n 1)
	geometry=$(xdotool getwindowgeometry --shell "$track_window")
	x=$(printf "%s\n" "$geometry" | sed -n "s/^X=//p")
	y=$(printf "%s\n" "$geometry" | sed -n "s/^Y=//p")

	xdotool mousemove --sync "$((x + 80))" "$((y + 40))" click 1
	sleep 2

	if xdotool search --onlyvisible --name "^Load track" >/dev/null 2>&1; then
		echo "track selection did not close the track dialog" >&2
		cat "$1/app.log" >&2
		exit 1
	fi
	if ! kill -0 "$app_pid" 2>/dev/null; then
		echo "application exited after selecting the track" >&2
		cat "$1/app.log" >&2
		exit 1
	fi
	import -window "$main_window" "$1/after.png"
	compare_status=0
	compare -metric AE "$1/before.png" "$1/after.png" null: 2>"$1/diff" || compare_status=$?
	if [ "$compare_status" -eq 0 ]; then
		echo "track selection did not change the main map view" >&2
		exit 1
	fi
	if [ "$compare_status" -gt 1 ]; then
		cat "$1/diff" >&2
		exit "$compare_status"
	fi
	echo "Track-open callback passed"
' sh "$tmpdir" "$app" "$repo_dir"
