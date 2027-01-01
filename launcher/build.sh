#!/bin/sh
# Build gangstarrio_nx.nro (the launcher) with the runtime's launcher build
# (devkitPro's 64-bit toolchain container). Build the wrapper first
# (../build.sh): the NRO carries ../gangstarrio_nx.nsp and ../gangstarrio_nx.build.
HERE="$(cd "$(dirname "$0")" && pwd)"
LAUNCHER_DIR="$HERE" PAYLOAD=gangstarrio_nx exec sh "$HERE/../runtime/launcher/build.sh" "$@"
