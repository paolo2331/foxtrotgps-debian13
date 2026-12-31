# UI regression checks

The UI regression checks load the GtkBuilder resource in a fixed Xvfb display with isolated settings and map downloads disabled.

- `ui-resource-smoke.sh` loads, shows, and closes each top-level UI object that the application loads independently.
- `visual-regression.sh` captures the main window, opens, fills, and cancels the Add POI dialog, and renders the track list with a fixture GPX filename, then compares the screens to PNG baselines. The track-list screenshot exercises the UI resource; the POI test exercises a real mouse and keyboard interaction.
- `track-open-smoke.sh` starts the application with an isolated directory and fixture GPX, opens the real track dialog with Ctrl+T, selects the fixture, and verifies that the callback closes the dialog, changes the main map view, and leaves the application running. It needs no GPS, map, or external service.

Run them through `make check` in the Debian 13 container (or a Debian 13 system with the test dependencies installed). To refresh the images after an intentional UI change, run `tests/visual-regression.sh --record-baseline` inside that container, inspect the images, and include only the reviewed baselines.
