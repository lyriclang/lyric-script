# Debugging

`lyric-script dap` speaks the [Debug Adapter Protocol](https://microsoft.github.io/debug-adapter-protocol/) on
standard input and standard output. An editor that starts a debug adapter as a program starts it as
`lyric-script dap`, with no argument.

## A session

The script to debug and its rights are in the `launch` request. For this script:

```text file=words.txt
apple pear apple
plum
```

```lyrs file=tally.lyrs
import std.fs { readText }

var counts: Map<string, int> = [:]
for (word in readText(args[0]).words()) {
    counts[word] = (counts[word] ?? 0) + 1
}
println(counts)
```

```console
$ lyric-script run --allow file tally.lyrs words.txt
{"apple": 2, "pear": 1, "plum": 1}
```

the arguments of `launch` are:

```json launch
{
    "program": "tally.lyrs",
    "args": ["words.txt"],
    "allow": ["file"],
    "stopOnEntry": true
}
```

| Field | What it is |
|---|---|
| `program` | the script, needed |
| `args` | its arguments |
| `cwd` | the folder it runs in |
| `env` | environment variables, set over the adapter's own |
| `allow` | rights, each as `--allow` takes it |
| `allowAll` | every right |
| `stopOnEntry` | stop before the first statement |
| `noDebug` | run without stopping |

`attach` is refused. The rights are those `run` has: `allow`, the trust list and the clock. Nobody is asked, so
a right that would be asked for is refused, and the message says to add it to `allow`. A script that does not
compile fails the launch with its first diagnostic.

## While it runs

Breakpoints are set by file and line, and take the first line at or after it that has a statement. A script stops
before a statement, so you can step over, into and out of calls, or pause a running script. At a stop the editor
shows the frames and the variables, with `Locals` and `Globals`.

`evaluate`, which an editor uses for watches and hovering, reads a name in sight or a path from one, such as
`counts`, `point.x` or `list[2]`. It runs no code of the script, so it does not call a function.

What the script writes arrives as output, and its exit code at the end. Ending the session ends the script: its
`defer`s run.

## What does not stop

- The standard library: a step into one of its functions goes over it. Its frames have no source.
- A panic or an uncaught error: the adapter offers no breakpoint for them, and by the time a panic is reported its
  frames are gone. The reports are output.

A host of Lyric 5 debugs a script the same way, through the API ([chapter 6](06-embedding.md#debugging)).

Back: [embedding](06-embedding.md).
