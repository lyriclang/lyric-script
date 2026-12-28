#!/usr/bin/env bash
# The release archive of one target (design/v1, 14 S13a):
#
#   package.sh <binary> <rid> <version> <outdir>
#
# The version is the one the binary says it is; <version> may be empty, else it must be that one.
# The files stand in the archive without a folder around them. Writes
# <outdir>/lyric-script-<version>-<rid>.tar.gz (.zip for win-*) and never over an existing file.
set -euo pipefail

die() { echo "package.sh: $*" >&2; exit 1; }

[ $# -eq 4 ] || die "usage: package.sh <binary> <rid> <version> <outdir>"
binary=$1 rid=$2 wanted=$3 outdir=$4
root=$(cd "$(dirname "$0")/.." && pwd)

[ -f "$binary" ] || die "no binary at $binary"
case $binary in */*) ;; *) binary=./$binary ;; esac

said=$("$binary" --version | tr -d '\r')
version=$(printf '%s\n' "$said" | sed -n '1s/^lyric-script \([0-9A-Za-z.+-]*\) .*/\1/p')
[ -n "$version" ] || die "no version in what the binary says: $said"
[ -z "$wanted" ] || [ "$wanted" = "$version" ] || die "the binary is $version, not $wanted"

case $rid in
    win-*) ext=zip exe=.exe ;;
    linux-* | osx-*) ext=tar.gz exe= ;;
    *) die "unknown target $rid" ;;
esac

mkdir -p "$outdir"
outdir=$(cd "$outdir" && pwd)
archive=$outdir/lyric-script-$version-$rid.$ext
[ ! -e "$archive" ] || die "$archive exists already"

stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT

# `lys` is the short name of the same program, which never reads argv[0]: a link where the archive
# keeps links, a second copy on Windows.
cp "$binary" "$stage/lyric-script$exe"
chmod 755 "$stage/lyric-script$exe"
if [ "$ext" = zip ]; then
    cp "$stage/lyric-script.exe" "$stage/lys.exe"
else
    ln -s lyric-script "$stage/lys"
fi
cp "$root/LICENSE" "$root/README.md" "$root/THIRD_PARTY_NOTICES" "$stage/"

if [ "$ext" = zip ]; then
    # Windows' own tar writes a zip; the tar of Git Bash cannot
    "$SYSTEMROOT/System32/tar.exe" -a -cf "$(cygpath -w "$archive")" -C "$(cygpath -w "$stage")" \
        lyric-script.exe lys.exe LICENSE README.md THIRD_PARTY_NOTICES
else
    # without it the tar of macOS adds a ._ file for every extended attribute
    COPYFILE_DISABLE=1 tar -czf "$archive" -C "$stage" lyric-script lys LICENSE README.md THIRD_PARTY_NOTICES
fi

echo "$archive"
