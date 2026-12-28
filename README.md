# Lyric-Script

A statically typed scripting language of the Lyric family: scripts for the terminal, and scripts inside a
program. A script holds no right it is not given, and a program that runs one gives it a budget and reloads it
while it runs. It is written in Lyric 5: one program, `lyric-script`, and a library that embeds it in Lyric 5
or C.

## An example

The ten most frequent words of some files:

```lyrs file=topwords.lyrs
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

```text file=a.txt
the cat and the dog
The end
```

```console
$ lyric-script run --allow file topwords.lyrs a.txt
     3 the
     1 cat
     1 and
     1 dog
     1 end
```

## Install

From 1.0.0 on the [releases page](https://github.com/lyriclang/lyric-script/releases) holds an archive per
platform. Check it against `SHA256SUMS`, unpack it into a folder of its own and put that folder on your `PATH`.
`lys` is the short name of the same program as `lyric-script`.

The Linux program needs glibc 2.31 or newer, the macOS one macOS 13 or newer. The macOS program is not
notarised: if macOS refuses to start a downloaded one, run `xattr -d com.apple.quarantine lyric-script` in its
folder.

From source: `lyric build --profile release` with the Lyric 5 that [`lyric5.pin`](lyric5.pin) names.

## First steps

```console
$ lyric-script -e "[3, 1, 2].sorted()"
[1, 2, 3]
```

`lyric-script script.lyrs` runs a script, `check` compiles it only, `test`, `fmt` and `explain` are the tools
around it. The [guide](docs/guide/README.md) takes it from there.

## Embedding

A program in Lyric 5 or C loads a script into an instance, runs its top level once and calls its functions.
Each call may have a budget of fuel, time and memory, and a halted call can go on or be given up.
The program's own functions are modules the script imports, with a right to ask for where it wants one.
A running script can be replaced by a new version that keeps its state.
The [guide on embedding](docs/guide/06-embedding.md) shows it in both languages, from the hosts in
[`examples/hosts`](examples/hosts).

## Debugging

An editor debugs a script with `lyric-script dap`, the Debug Adapter Protocol on standard input and output,
and a host of Lyric 5 has the same debugger in its API: [debugging](docs/guide/07-debugging.md).

## Stability

A program that compiles without an error and runs under 1.0 does so under every 1.x, with the same result,
except where it rests on a fault that is fixed. The
[chapter on stability](https://github.com/lyriclang/lyric-spec/blob/script/spec/18-stability.md) says what a
1.x may add and what is not promised.

## The family

- **[Lyric 5](https://github.com/lyriclang/lyric)** is the native language: performance, applications, servers.
  It is the reference: Lyric-Script deviates from it only where a scripting language needs to, and each
  deviation is listed with its reason
  ([`09-syntax-und-reflexion.md`](design/v1/spec/09-syntax-und-reflexion.md)).
- **Lyric-Script** (this repository) is written in Lyric 5: compiler and bytecode VM are a Lyric 5 library, the
  command line is one program, and source files end in `.lyrs`. Its design is in
  [`design/v1/spec/`](design/v1/spec/).
- The Lyric 4.x line ends here. Its last tree, the C# toolchain with the .NET VM, is the tag
  [`v4.6-final`](https://github.com/lyriclang/lyric-script/tree/v4.6-final) (never released) and the branch
  `archive/4.x`; its documents are in [`docs/archive/4.x/`](docs/archive/4.x/).

## License

MIT, see [`LICENSE`](LICENSE).
