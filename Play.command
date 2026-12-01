#!/bin/sh
# Run from the project folder so the MARS dictionary file syscall works.
set -eu
cd "$(dirname "$0")"
jar=${MARS_JAR:-}
if [ -z "$jar" ]; then
    for candidate in ./*[Mm][Aa][Rr][Ss]*.jar "$HOME"/Downloads/*[Mm][Aa][Rr][Ss]*.jar; do
        if [ -f "$candidate" ]; then jar=$candidate; break; fi
    done
fi
if [ -z "$jar" ] && [ "$(uname)" = Darwin ]; then
    jar=$(osascript -e 'POSIX path of (choose file with prompt "Choose your MARS 4.5 JAR")')
fi
if [ ! -f "$jar" ]; then
    echo "Place your MARS 4.5 JAR beside Play.command, or set MARS_JAR to its absolute path."
    exit 1
fi
if [ "${1:-}" != "--console" ]; then exec java -jar "$jar"; fi
exec java -jar "$jar" nc ae1 se2 console.asm
