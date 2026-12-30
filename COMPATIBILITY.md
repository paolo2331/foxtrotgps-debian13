# Debian 13 compatibility matrix

## Compatibility target and result

The selected target is GTK 2.24 with GtkBuilder. The source and UI resource now use GtkBuilder, and the project builds and passes its regression suite in a Debian 13 (trixie) container without libglade. GTK 3 remains a fallback if later compatibility work finds an API or UI requirement that GTK 2 cannot meet.

## Dependency and API matrix

| Dependency or API | Current source use | Debian 13 status | Decision | Evidence / remaining work |
|---|---|---|---|---|
| GTK 2 / GDK 2 / GThread | UI and application code use GTK 2 | GTK 2.24.33 runtime and development packages are available; Debian categorizes them as oldlibs | Keep GTK 2 for this port phase | Full source build and regression suite pass on Debian 13. This is not a long-term GTK support claim. |
| libglade 2 | No active source or build-system use remains | libglade2-dev is unavailable | Removed; GtkBuilder replaces it | Debian 13 configure, compile, and tests pass without libglade installed. |
| UI description | data/foxtrotgps.ui, GtkBuilder XML converted from the upstream Glade resource | GtkBuilder is included in GTK 2 | Keep a single GtkBuilder resource | The converted resource preserves the upstream UI declarations. All nine separately loaded top-level windows/dialogs are smoke-tested; the app starts and the Add POI interaction passes. |
| Signal connection | gtk_builder_connect_signals() resolves exported application handlers | GtkBuilder supports signal connection | Keep name-based signal connections with -export-dynamic | The converted resource contains all 164 signal declarations. The menu action previously connected to expose-event now uses GtkAction's connect-proxy signal so the optional gpscorrelate check still updates the proxy. |
| libcurl | Required via libcurl; used for HTTP requests and tile downloads | Development packages are available | Keep | Builds on Debian 13. Review any remaining compiler warnings and runtime integrations separately. |
| SQLite 3 | Required via sqlite3; used for POI and photo data | Development package is available | Keep | Builds on Debian 13. |
| libexif | Required via libexif; used for photo geotagging | libexif-dev is available | Keep | Builds on Debian 13. |
| libxml2 | Required via libxml-2.0; used for GPX/route XML | Development package is available | Keep | Builds on Debian 13. |
| libgps | Required at version >= 2.90; source uses gpsd API | libgps-dev 3.25 is available | Keep | Compile passes with Debian 13 headers. Live gpsd behavior still needs workflow verification. |
| BlueZ | Optional in configure.ac; enables heart-rate monitor support | Development package is available | Keep optional detection | Core build passes with the optional feature enabled. Runtime Bluetooth behavior is not covered here. |
| GLib / GSettings | Required by configure and source; schema installed from data | Debian 13 GLib packages are available | Keep | UI regression checks use an isolated compiled schema. Packaging install paths still need verification. |
| Build and UI test tools | Autotools, gettext/intltool, help2man, texinfo, ImageMagick, Xvfb, xdotool | Available in Debian 13 | Use ci/Dockerfile.debian13 for repeatable build and regression checks | make check passes in the Debian 13 container. libsoup appears in old build metadata but is not checked by configure or used by the inspected source. |
| Regression suite | Converter unit checks, UI resource smoke, visual UI checks | Runs with GLib and GTK 2 | Preserve and extend during porting | All three Automake checks pass on Debian 13. Track-list visual uses a fixture filename; it does not drive the app's track-open callback. |

## Source-level GtkBuilder scope

- The upstream Glade 2 XML was converted to GtkBuilder XML and is installed as foxtrotgps.ui.
- The app loads the full resource at startup and loads selected top-level windows/dialogs through gtk_builder_add_objects_from_file().
- The shared widget lookup helper now finds objects through their owning GtkBuilder. GtkAction proxies are returned for menu items represented as GtkActions.
- The app sets the gettext translation domain before loading each resource and connects signal handlers through GtkBuilder.
- One menu-item expose-event could not be represented by the converter because it became a GtkAction. Its dependency check now runs when GtkUIManager connects the action proxy.
- UI resource smoke tests load, show, and close each independently loaded root. Visual tests cover the main window, a real Add POI open/fill/cancel interaction, and a fixture-backed track-list resource.

## Decision status

Implemented and validated for this phase: GTK 2 + GtkBuilder.

The Debian 13 build and regression suite pass without libglade. This phase does not verify every application callback or optional integration, and it does not complete Debian packaging.

## Remaining verification

1. Exercise the remaining user workflows, including track open/import/export, POIs/waypoints, GPS input, and optional integrations.
2. Inventory runtime and packaging dependencies against Debian 13 and add native Debian packaging.
3. Verify install, launch, upgrade/replace, and clean removal from a built Debian package.
