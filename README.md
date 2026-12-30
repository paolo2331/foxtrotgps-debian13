# foxtrotgps-debian13

> **Work in progress:** This repository is not a ready-to-run Debian 13 port. Cloning it will not give you a FoxtrotGPS application that runs on Debian 13 yet.

The code baseline is FoxtrotGPS `1.2.2+bzr332`. The port keeps GTK 2 and replaces libglade with GtkBuilder. A Debian 13 container build and UI regression checks are used to verify this migration; packaging and full workflow verification remain separate steps.

See [AGENT.md](AGENT.md) for the port plan and [UPSTREAM.md](UPSTREAM.md) for source provenance and baseline build/test findings.
