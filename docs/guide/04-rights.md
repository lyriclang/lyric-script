# Rights

A script holds no right it is not given. What reaches outside the script belongs to a class of rights, and a
script asks for the classes its imports reach. They are checked when it loads, before anything runs.

| Class | What asks for it |
|---|---|
| `file` | `std.fs` |
| `net` | `std.net`, `std.net.http` |
| `process` | `std.process`, a command literal |
| `os` | `std.os`: the environment, signals, the working directory |
| `clock` | `std.time`, `std.random.system`, `std.crypto.system`. A run from the command line always holds it |
| `native` | nothing of the standard library |

Everything else, among it `std.math`, `std.json`, `std.regex` and `std.random` with a seed, asks for nothing.

## `--allow`

`--allow` names the classes, separated by commas, and `-A` gives every one. It stands before the file.

```lyrs file=show.lyrs
import std.fs { readText }

print(readText(args[0]))
```

```text file=data/note.txt
remember the milk
```

```console exit=2
$ lyric-script run show.lyrs data/note.txt
error[LYS-CAP0001]: the right 'file' was not given: import std.fs (show.lyrs:1)
  = help: lyric-script run --allow file …, or -A for every right
```

```console
$ lyric-script run --allow file show.lyrs data/note.txt
remember the milk
```

Where standard input and standard error are a terminal, a run that lacks a right asks instead: `j` allows it for
this run, `i` always, `N` (or nothing) not at all.

`check` asks for no rights: it compiles only.

## Scopes

`file` and `net` can be narrowed. `--allow file=data` reaches what lies at or below `data`, and
`--allow net=example.org:80` one host and port. In a file's path, links and `..` are followed before the check.
What lies outside is refused as the system refuses it, with an `IoError` of kind `PermissionDenied`:

```console exit=1
$ lyric-script run --allow file=data show.lyrs show.lyrs
error: permission denied: show.lyrs (outside the scopes this run was given)
    at File.openWith (std/fs.lyrs:94)
    at File.open (std/fs.lyrs:53)
    at readText (std/fs.lyrs:193)
    at <script> (line 3)
```

A scope binds the script's own calls, not a program it starts with `process`.

## The frontmatter

A script can say in a block at its top, between two `---` lines, what it depends on
([chapter 5](05-programs.md#dependencies)). It cannot give itself rights: a right comes from whoever runs the
script.

```lyrs file=asks.lyrs
---
[package]
toolchain = ">=1.0"
---
println("no rights here")
```

```console
$ lyric-script asks.lyrs
no rights here
```

## The trust list

For a script you run often, `trust` writes the classes into your trust list, in your configuration directory
(`LYRIC_SCRIPT_CONFIG` names another one). The script then runs without `--allow`, in a pipe or under cron too.

```console
$ lyric-script trust show.lyrs --allow file
trusted <dir>/show.lyrs: file
$ lyric-script trust --list
file  <dir>/show.lyrs
$ lyric-script show.lyrs data/note.txt
remember the milk
$ lyric-script trust --revoke show.lyrs
revoked <dir>/show.lyrs
```

The entry belongs to the path, not to the content: a script that changes stays trusted. Without `--allow`,
`trust` takes the classes the script asks for. A folder can be trusted too, with `--allow`.

The code of `-e` is your own and holds what it asks for. A script read from standard input, `lyric-script -`,
holds what `--allow` gives it and nothing more.

## An editor or a host

No one is asked where there is no terminal to ask at. An editor that debugs a script gives the rights in the
`launch` request's `allow` field ([chapter 7](07-debugging.md)). A host gives an instance its rights when it
loads the script, and it holds `clock` only if the host gives it. A script that asks for more does not load:

```lyric from=examples/hosts/lyric5/src/main.lyr#rights
try {
    vm.load("cheat.lyrs", cheat);
    println("the cheat loaded");
} catch (e: LoadError) {
    println(f"the cheat: {e.message()}");
}
```

That prints `the cheat: the script asks for rights it was not given: cheats`, from the
[example host](../../examples/hosts/lyric5/src/main.lyr).

Next: [programs](05-programs.md). Back: [scripts](03-scripts.md).
