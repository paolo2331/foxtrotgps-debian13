# FoxtrotGPS on Debian 13

This fork updates the FoxtrotGPS `1.2.2+bzr332` source baseline for Debian 13. It keeps GTK 2 and uses GtkBuilder in place of libglade. Debian packaging is provided in `debian/`.

## Build and checks

On Debian 13 with the package build dependencies installed, build the binary package and run the focused regression suite:

```sh
dpkg-buildpackage -us -uc -b
```

The build runs `make check`, covering converter cases, GtkBuilder resource loading, UI regression checks, and opening a track through the application callback. The resulting `.deb` is written to the parent directory. Install it with `apt install ./foxtrotgps_<version>_<architecture>.deb`.

The package and its installed UI file, translations, GSettings schema, desktop entry, icons, and man page have been checked on Debian 13. A launch under Xvfb was also checked. This does not claim full live workflow coverage: GPS input needs gpsd and a receiver or feed; map tiles and geocoding need network services; Bluetooth heart-rate input needs supported hardware and BlueZ.

See [COMPATIBILITY.md](COMPATIBILITY.md) for the Debian 13 compatibility decisions and [UPSTREAM.md](UPSTREAM.md) for source provenance and baseline details.
