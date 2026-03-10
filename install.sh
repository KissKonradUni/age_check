#!/usr/bin/env sh
set -eu

PREFIX="/usr/local"
BINDIR="$PREFIX/bin"
ETC_DIR="/etc/os-age"
ETC_FILE="$ETC_DIR/users"

if [ "${1:-}" = "--prefix" ]; then
    if [ $# -lt 2 ]; then
        echo "Usage: $0 [--prefix PATH]" >&2
        exit 2
    fi
    PREFIX="$2"
    BINDIR="$PREFIX/bin"
fi

if command -v sudo >/dev/null 2>&1; then
    AS_ROOT="sudo"
else
    AS_ROOT=""
fi

echo "Building binaries..."
make clean
make all

echo "Installing binaries to $BINDIR..."
$AS_ROOT install -d -m 0755 "$BINDIR"
$AS_ROOT install -m 0755 get-age "$BINDIR/get-age"
$AS_ROOT install -m 0755 set-age "$BINDIR/set-age"

echo "Preparing $ETC_DIR..."
$AS_ROOT install -d -m 0755 "$ETC_DIR"
if [ ! -f "$ETC_FILE" ]; then
    $AS_ROOT sh -c "umask 022 && : > '$ETC_FILE'"
fi
$AS_ROOT chmod 0644 "$ETC_FILE"

echo "Install complete."
echo "Use: sudo set-age <UID> <YYYY-MM-DD>"
echo "Then: get-age [--uid N] [--text]"
