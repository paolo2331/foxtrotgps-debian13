#!/bin/sh
set -eu
cd "$(dirname "$0")"
exec xvfb-run -a -s "-screen 0 1024x768x24 -dpi 96 -nolisten tcp" ./test-ui-resources
