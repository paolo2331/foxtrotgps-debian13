# UI regression checks

The UI regression checks load the GtkBuilder resource in a fixed Xvfb display with isolated settings and map downloads disabled.

- `ui-resource-smoke.sh` loads, shows, and closes each top-level UI object that the application loads independently.
- `visual-regression.sh` captures the main window, opens, fills, and cancels the Add POI dialog, and renders the track list with a fixture GPX filename, then compares the screens to PNG baselines. The track-list screenshot exercises the UI resource; the POI test exercises a real mouse and keyboard interaction.

Run both through `make check` in the legacy baseline container. To refresh the images after an intentional UI change, run `tests/visual-regression.sh --record-baseline` inside that container, inspect the images, and include only the reviewed baselines.
