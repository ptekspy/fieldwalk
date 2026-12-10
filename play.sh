#!/bin/sh
set -eu
cd "$(dirname "$0")"
if [ ! -x build/fieldwalk ]; then
    ./build.sh
fi
exec ./build/fieldwalk "$@"
