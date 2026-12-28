# Lyric-Script

A statically typed scripting language of the Lyric family: scripts for the terminal, extensions
for hosts with a sandbox, an instruction budget and hot reload, and embedding in Lyric 5 programs.

> **In development.** The design is complete ([`design/v1/spec/`](design/v1/spec/)); the
> implementation follows the plan to `lyric-script 1.0.0` (milestones S0–S15, with SC after S7, in
> [`14-migration-und-umsetzungsplan.md`](design/v1/spec/14-migration-und-umsetzungsplan.md)).
> The core of the language runs — functions, structs, classes, enums, loops, `int` and `float`,
> strings and f-strings, `print`/`println` —; collections, generics, errors, modules and the
> standard library follow. Where it stands: [`STATUS.md`](STATUS.md).

```
lyric-script run examples/scripts/tally.lyrs    # or: lyric-script examples/scripts/tally.lyrs
lyric-script check --json script.lyrs           # diagnostics as JSON lines
lyric-script run --reload v2.lyrs main.lyrs    # run, then load v2.lyrs as the new version, with a report
lyric-script run --watch main.lyrs              # keep running, reload when a file of the program changes
```

A host reloads a script that runs with `Vm.reload` (Lyric 5) or `lyrs_instance_reload` (C): a `var` of the
same name and type keeps its value, the objects of a class that gained a field stay the same objects, and
`@Migrate` changes the type of a `var`. The example hosts in [`examples/hosts`](examples/hosts) show it.

## Debugging

An editor that starts a debug adapter as a program (Debug Adapter Protocol, standard input and output) starts it
with:

```
lyric-script dap
```

The script to debug and its rights are in the `launch` request, whose fields are `program`, `args`, `cwd`, `env`,
`allow`, `allowAll`, `stopOnEntry` and `noDebug`:

```json
{ "program": "tally.lyrs", "args": ["words.txt"], "allow": ["file"], "stopOnEntry": true }
```

## What 1.0 promises

A program that compiles without an error and runs under 1.0 does so under every 1.x, with the same result, except
where it rests on a fault that is fixed. A 1.x only adds: names, members, options, warnings, and variants of an enum
marked `@NonExhaustive`, over which a `match` writes a `_`. The wording of messages, the bytecode and the style of
`fmt` are not promised; a host's API in Lyric 5 and C only gains. The specification's chapter "Stability" says it
as rules.

## Install

From 1.0.0 on the [releases page](https://github.com/lyriclang/lyric-script/releases) holds an archive per platform.
Check it against `SHA256SUMS`, unpack it into a folder of its own and put that folder on your `PATH`.
`lys` is the short name of the same program as `lyric-script`.

The Linux program needs glibc 2.31 or newer, the macOS one macOS 13 or newer. The macOS program is not
notarised: if macOS refuses to start a downloaded one, run `xattr -d com.apple.quarantine lyric-script` in its
folder.

From source: `lyric build --profile release` with the Lyric 5 that [`lyric5.pin`](lyric5.pin) names.

## The family

- **[Lyric 5](https://github.com/lyriclang/lyric)** is the native language: performance,
  applications, servers. It is the **reference** — Lyric-Script deviates from it only where a
  scripting language needs to, and every deviation is listed with its reason
  ([`09-syntax-und-reflexion.md`](design/v1/spec/09-syntax-und-reflexion.md), the collected table).
- **Lyric-Script** (this repository) is written **in Lyric 5**: compiler and bytecode VM are a
  Lyric 5 library, the command line is one binary `lyric-script`, source files end in `.lyrs`.
- The Lyric 4.x line ends here. Its last tree, the C# toolchain with the .NET VM, is the tag
  [`v4.6-final`](https://github.com/lyriclang/lyric-script/tree/v4.6-final) (never released;
  kept as a behaviour oracle) and the branch `archive/4.x`; its documents are in
  [`docs/archive/4.x/`](docs/archive/4.x/).

## What it will look like

The target picture from the design (not yet runnable; milestone SC makes it the acceptance test,
[`15-script-charakter.md`](design/v1/spec/15-script-charakter.md) C7):

```
#!/usr/bin/env lyric-script
import std.fs { readText }

var counts: Map<string, int> = [:]
for (path in args) {
    for (word in readText(path).words()) {
        let w = word.toLower()
        counts[w] = (counts[w] ?? 0) + 1
    }
}
for ((word, n) in counts.entries().sortedByKey { -it.1 }.take(10)) {
    println(f"{n:>6} {word}")
}
```

## License

MIT — see [`LICENSE`](LICENSE).
