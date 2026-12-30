# Upstream source baseline

## Provenance

- Project: FoxtrotGPS
- Upstream version: `1.2.2+bzr332` (Bazaar revision 332)
- Source package: Ubuntu Noble `foxtrotgps 1.2.2+bzr332-1build4`, universe component
- Source package directory: <https://archive.ubuntu.com/ubuntu/pool/universe/f/foxtrotgps/>
- Package metadata: <https://packages.ubuntu.com/source/noble/foxtrotgps>
- Retrieval: downloaded with `apt-get source --download-only foxtrotgps=1.2.2+bzr332-1build4` from an Ubuntu 24.04 container. APT validated the source index using the Ubuntu archive keyring; the archive files match the SHA-256 values in the source descriptor.
- Upstream files imported: the `.orig.tar.gz`, `.orig-changelog.tar.gz`, and `.orig-screenshots.tar.gz` contents. The upstream `README` remains at its original path; the port status is documented in `README.md`.
- The Ubuntu/Debian packaging tarball was inspected but is not imported as active `debian/` packaging. It requires the obsolete libglade development package and contains Ubuntu package metadata.

### Source archive checksums

SHA-256 values are from the source package descriptor:

| Archive | SHA-256 |
| --- | --- |
| `foxtrotgps_1.2.2+bzr332.orig.tar.gz` | `fa1abc20d4dae87e021e9aee1990dc61c57d3b59df235d52219765d1a03529fa` |
| `foxtrotgps_1.2.2+bzr332.orig-changelog.tar.gz` | `6ce8781aed520861decd3d6d5f7a1a6b55e9d013220784b7fd4f4bc36d5bd125` |
| `foxtrotgps_1.2.2+bzr332.orig-screenshots.tar.gz` | `7896c9635d20ddbdea8c3d711d119d58dc6ab52501386c3ce684414761b6f235` |

## License and copyright

The application source includes `COPYING` with GNU GPL version 2. The manual in `doc/foxtrotgps.texi` separately declares Creative Commons Attribution-ShareAlike 3.0 Unported. Debian's machine-readable copyright record identifies Joshua Judson Rosen (2010-2012) and Marcus Bauer (2008-2010) for upstream files. Preserve all imported license, attribution, and copyright notices, including the manual's separate license. The source package's separate Debian packaging copyright applies only if that packaging is later reused.

## Build system and dependencies

The source uses Autoconf, Automake, Libtool, and `pkg-config`. `configure.ac` checks for:

- GTK 2, GDK 2, and GThread
- libglade 2
- libcurl
- SQLite 3
- libexif
- libxml2
- libgps 2.90 or newer
- BlueZ (optional; enables heart-rate monitor support)
- GLib GSettings support

The source package's build metadata also lists gettext/intltool, help2man, texinfo, ImageMagick, libsoup, and the Debian helper tools. Its packaging creates local links for the bundled screenshots and changelog before building documentation; a direct source build needs the same setup.

## Original baseline tests and pre-port results

The imported upstream source contains no test files and declares no Automake `TESTS` or `check_PROGRAMS`; its original `make check` only performs translation-file checks. The imported baseline had no functional tests. The port now includes four GLib converter cases plus GtkBuilder resource smoke and visual UI checks under tests/; they run through Automake's make check target.

- **Ubuntu 24.04 reference build and tests:** `./autogen.sh`, `./configure`, `make -C doc stamp-vti`, `make -j2`, and `make check` completed successfully. The translation check and all four converter cases passed. The build emitted legacy Autoconf and GTK deprecation warnings.
- **Reproduce in Docker:** `docker build -f ci/Dockerfile.legacy-baseline -t foxtrotgps-baseline .` installs the legacy build dependencies, builds the application, and runs the test suite.
- **Historical pre-port Debian 13 configure check:** GTK 2 development files were available, but libglade2-dev had no candidate. The original source stopped at PKG_CHECK_MODULES(GLADE, [libglade-2.0]).
- **Current GtkBuilder port validation:** docker build -f ci/Dockerfile.debian13 -t foxtrotgps-debian13-gtkbuilder . builds the source and passes all three make check tests on Debian 13 without libglade.

The Ubuntu container remains a reference environment for the unmodified upstream baseline. Current Debian 13 validation is recorded in COMPATIBILITY.md.
