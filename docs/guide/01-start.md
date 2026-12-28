# Getting started

## Install

The [README](../../README.md#install) says how to install: an archive from the releases page, or a build from
source. An archive holds `lyric-script` and `lys`, the same program under a short name. This guide writes
`lyric-script`.

## The first script

A script is a file of statements that run from top to bottom. There is no `main` to write.

```lyrs file=hello.lyrs
let name = args.first() ?? "world"
println(f"Hello, {name}!")
```

```console
$ lyric-script run hello.lyrs
Hello, world!
$ lyric-script hello.lyrs Ada
Hello, Ada!
```

`run` compiles the script and runs it, and a file name alone does the same. `args` holds what follows the file.
Options of `run` stand before the file: what follows the file belongs to the script.

## A shebang

A first line that starts with `#!` is skipped by the language, so a script can name its interpreter:

```lyrs file=greet.lyrs
#!/usr/bin/env lyric-script
println("Hi.")
```

```console
$ lyric-script greet.lyrs
Hi.
```

On Linux and macOS, `chmod +x greet.lyrs` makes the file executable, and `./greet.lyrs` starts it.

## Check without running

`check` compiles a script and runs nothing. It says nothing when all is well:

```console
$ lyric-script check hello.lyrs
```

A fault is reported with its place, and the exit code is 1. This script is wrong on purpose:

```text file=wrong.lyrs
let count: int = "three"
```

```console exit=1
$ lyric-script check wrong.lyrs
error[LYS-SEM0001]: expected int, found string
 --> wrong.lyrs:1:18
  |
1 | let count: int = "three"
  |                  ^^^^^^^
```

## One-liners

`-e` runs a text as a script. The value of its last expression is printed, unless it is `void`:

```console
$ lyric-script -e "(1..=100).sum()"
5050
```

`-n` runs the text once for each line of standard input, with `line`, `fields` (the words of the line) and
`lineNo`. `-p` does the same and writes `line` after each turn. `-F` sets another separator for `fields`, and
`--begin` and `--end` run before and after the lines.

```text file=fruit.txt
apple 3
pear 5
```

```console
$ lyric-script -n -e "println(fields[0])" < fruit.txt
apple
pear
$ lyric-script -p -e "line = line.toUpper()" < fruit.txt
APPLE 3
PEAR 5
$ lyric-script -n --begin "var sum = 0" -e "sum += int.parse(fields[1])" --end "sum" < fruit.txt
8
```

In a one-liner a module of the standard library is there under its last name, without an `import`: `fs`, `path`,
`os`, `json`, `time`. The text is yours, so it holds the rights it asks for
([chapter 4](04-rights.md)).

```console
$ lyric-script -e "path.fileName(\"reports/2026/june.txt\")"
june.txt
```

## The cache

`run` keeps a script's compiled bytecode, so a second run of the same source starts without compiling. The cache
is in the user's cache directory: `%LOCALAPPDATA%\lyric-script\cache` on Windows,
`$XDG_CACHE_HOME/lyric-script` or `~/.cache/lyric-script` elsewhere. `LYRIC_SCRIPT_CACHE` names another place.
A file from another toolchain or another source is not used. `lyric-script clean` empties the cache.

Next: [the language](02-language.md).
