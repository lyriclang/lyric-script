# Changelog

What each release changed for a user of Lyric-Script. The Lyric 4.x changelog up to 4.6 is
archived at [`docs/archive/4.x/CHANGELOG.md`](docs/archive/4.x/CHANGELOG.md).

## 1.0.0 — unreleased

Lyric-Script 1.0 is a new language of the Lyric family, written in Lyric 5, not an update of
Lyric 4.x: nothing of the 4.x toolchain carries over, and 4.x programs reach it through
`lyric-script fix --from-4` (design 14). The design is [`design/v1/spec/`](design/v1/spec/).

### Distribution (milestone S13)

From 1.0.0 on every release has an archive for Linux (x64, arm64), Windows (x64) and macOS (arm64), holding
`lyric-script` and its short name `lys`, with a `SHA256SUMS` beside them.

### The script character (milestone SC)

**Running programs**

- `fn main(name: string, count: int, verbose: bool, label: string = "x", tag: ?string, files: string[])` is the
  command line: arguments, `--flag`, `--option value`, `--no-flag`, the choices of an enum, a rest, names in
  kebab case. The `///` lines above `main` are the help; `/// name (-v): text` gives a short form. `--help` and
  an argument that does not fit end the run before a right is asked for and before a statement runs. A list
  that is not the last parameter is an option given several times, `--tag a --tag b`.
- Statements and `fn main` stand in one file.
- One-liners: `lyric-script -e 'code'`, several `-e` too; `-n` and `-p` over the lines of standard input with
  `line`, `fields` and `lineNo`, `-F sep`, `-B`/`--begin`, `-E`/`--end`; `-` for a script on standard input. The
  value of the last expression is printed. A module of `std` is there by its last name
  (`fs`, `path`, `os`, `time`) without an `import`.

**Text, files and processes**

- The command literal, $`git log --oneline {branch}`: words split at blanks, each `{x}` one argument, a
  `string[]` several. No shell takes part; `| & ; < > * ? ~ $` outside quotes are refused with a hint. Its value
  is the output without the last line end, another exit code than 0 throws `ProcessError`; as a statement its
  output goes to the script's. It needs the right `process`. On Windows a `.cmd` or `.bat` file runs too.
- The regex literal, `re"\d+"`, checked when the script compiles and run in linear time; `contains`, `split`,
  `replace`, `find` and `captures` of a string take it. `std.regex` compiles a pattern at run time.
- `std.json`: `parse`, `format`, `json.of(value)` and the accessors of `Json`.
- `"""` and `f"""` strings drop the indentation their lines share; `r"""` stays as written.
- `string.words()`, `sortedByKey`, `fs.tempDir(prefix)`, `Output.text()`; `round(x, digits)`, `median`, `geomean`
  and `percentile` in `std.math`.

**Collections**

- `map`, `filter`, `flatMap`, `take`, `skip`, `zip`, `chunks`, `windows`, `sum`, `sorted`, `groupBy`, `toMap` and the
  other adapters stand at lists, ranges, `Set` and `Deque` and give a list; at an iterator they stay lazy.
- A trailing block takes a tuple apart: `pairs.map { (k, v) => f"{k}={v}" }`.

**Rights**

- The right `clock`, which every run from the command line holds: `std.time` and `std.random` need no `--allow`.
- `lyric-script trust PATH [--allow R]`, `--list`, `--revoke`. At a terminal a script that asks for rights is
  asked about once: this run, always, or no. A trusted script runs in a pipe, under cron and in an editor
  without `--allow`.
- The code of `-e` is the user's own and has the rights it imports.

**Language and library of Lyric 5.0**

- Interfaces are joined by `&`, `:: I & J`. A bound or a conformance written twice is refused.
- The names of Lyric 5.0: `s.bytes()`, `findAll`, `firstWhere` and `find`; the checked, saturating and wrapping
  arithmetic, the bit functions, `pow` and `clamp` as functions of `std.math`. An old name is refused with the
  one it has now; `5.abs()`, `2.0.sqrt()` and `s.substring(a, b)` are refused with what to write.
- `?T` where `?U` is expected; `if (let P = e) a else b` as an expression; `x[^n]` at a deque, a list and bytes.
- Type aliases with parameters, `type Pair<T> = (T, T)`; `StringView` is `string`; `mut fn` on a class's method
  has no effect.
- `import std { io { println }, fs as f, math.abs }`, an `import` in a block, `self.` for the package's own name.
- The methods of an `extend` block reach the modules that import its module. Every instance method is a value
  through its object. The constraints of a type's parameters are checked where the type is used.
- `assertPanics`, `Instant.ofEpochMillis`, `string.repeat` and six more members of `string`.
- An assignment as a condition is warned about; a second pair of parentheses says it is meant.

**Diagnostics**

- A form of Lyric 5 that Lyric-Script does not have (`&x`, `T[N]`, `comptime`, a macro, `@Test`, `Mutex`, …)
  is refused once, with what to write instead.
- A reserved word as a name says so; a fault inside a `match` leaves no second error; a deadlock names the call
  that waits.
- `lyric-script check --help` and `run -h` write the help.

### Security and embedding (milestone S8)

**Scopes on rights**

- `--allow file=./data` gives files below `./data` only; several scopes stand between commas. A call outside them
  throws an `IoError` of kind `PermissionDenied`; links and `..` are followed first. A trusted script is held to
  the scope too, where the run names one. A scope on `net` is accepted and takes effect with the network.

**Embedding in Lyric 5 and C**

- The package `lyric_script`: a host loads a script, calls its functions and reads a value, an error or a panic as
  the result. A script in a host holds only the rights the host gives it, `clock` included.
- A budget for each call: fuel, a deadline, the bytes it may allocate. A call that runs out halts, and the host
  resumes it or aborts it. An abort closes the script's files and ends its child processes.
- `start` and `step` for a host that must not block.
- Modules of the host, `import host.game`: functions, handles, structs, errors, maps and callbacks, with
  `@Requires("right")` on what asks for a right. `@ScriptApi` makes one from a Lyric 5 struct.
- A seed fixes the hashes of an instance; instances run in parallel on several threads.
- The C library `liblyric_script`, with what a host in Lyric 5 has: a load's options as a number
  (`lyrs_options_new`, the terminal among them), what a call used and where it halted, giving a call up,
  answering later, and objects the host makes and holds. Example hosts are in `examples/hosts/c`,
  `examples/hosts/lyric5` and `examples/hosts/jobs`.
- A call into a script is cheap, and the host reads what it used and where its budget halted it
  (`Instance.spent()`, `haltedAt()`).
- A halted or waiting call can be given up without losing the instance: `Instance.cancel(budget)` runs its
  `defer`s and `using`s, and no `catch` takes it.
- A function of the host may answer later (`Caller.park()`, `Instance.answer` and `fail`), and a kept callback
  can be started like a function (`startInvoke`).
- A host makes objects of a public class or struct (`Instance.create`), holds a class's by reference, reads and
  writes their `pub` fields, passes them to functions and keeps them across a reload.
- An object a function gave as an interface goes back in wherever that interface is taken, a private class's too.
- After an `init` or a reload whose top level did not run to its end, the instance takes no call until a reload
  runs one to its end; that reload carries only the `var`s that had been set.

**Processes**

- A command literal whose task is cancelled, by `withTimeout` for one, ends its child process.

### Hot reload (milestone S9)

**Reloading a script that runs**

- A host replaces the script of an instance with a new source while it runs: `Vm.reload(inst, name, source,
  budget)` in Lyric 5, `lyrs_instance_reload` in C. A `var` of the same name and type keeps its value, a `let`
  and the statements of the top level run again, a `var` that is new takes its initializer. The report says
  which: `carried`, `migrated`, `recomputed`, `reset`, `dropped`, `rebuilt`, `gone`.
- A source that does not compile, or asks for a right the instance lacks, is refused before anything changes:
  the instance runs on. The tasks of the old version are cancelled and their `defer`s run on the old code.
  Callbacks the host kept before a reload answer `Stale` after it.
- The objects of a class, struct or variant that changed are rebuilt in place: the same object, so every
  reference to it still reaches it; a new field takes its default, a removed one is dropped, a field whose type
  changed takes its default (or the binding is reset where it has none).
- `@Migrate fn score(old: int): float` before a `var` whose type changes gives it the new value from the old one.
  A hook that does not fit, or one that throws, leaves the old version standing (`LYS-SEM0933` to `0937`).
- Bytecode format 58: a module carries its state table, its field defaults and its hooks.

**The command line**

- `lyric-script run --reload v2.lyrs main.lyrs` runs `main.lyrs`, then loads each `--reload` file as the new
  source and says its report on standard error; with `--json` each is one `reload` object on standard output.
- `lyric-script run --watch main.lyrs` keeps the process open and reloads when the file, or a module of the
  program's own that it imports, changes; a change that does not compile shows its diagnostics and leaves the
  run standing; a program that ended starts again (`restart main.lyrs`).
- Everything the reload and watch paths say on standard error comes after what the program printed before it.
  With `--json` every message is one JSON object on standard output: a version that was not applied or not
  loaded says `"applied":false` and a `"reason"`.
- New diagnostics: `LYS-CLI0013` (a hook that does not fit the old version), `0014` (a misplaced `--reload` or
  `--watch`), `0015` (an instance that takes no reload now).
- The example hosts in `examples/hosts` reload a mod and keep its counter.

### The rest of the standard library (milestone S10)

- **Data**: `std.toml`, and `std.codec` for typed data: a type that lists `Codable` (or `Encode`, `Decode`) is read and
  written by `json.decode<T>`, `json.encode`, `toml.decode<T>` and `toml.encode`; `@Codec` renames or leaves out a field, and one
  the data lacks takes its default.
- **Bytes**: `std.encoding` (Base64, hex, UTF-16), `std.hash`, `std.compress` (gzip, zlib, deflate), `std.crypto` (SHA-2, SHA-1, MD5,
  HMAC) and `std.crypto.system` for random bytes.
- **Network**: `std.net` (TCP, UDP, addresses) and `std.net.http`, a client and a server for HTTP/1.1; `std.uri`. They need the right
  `net`, which takes scopes: `--allow net=example.org:80`. There is no `https` yet.
- **Terminal**: `std.term` with size, styles, keys, mouse and paste. However a run ends, the terminal is put back.
- **Reflection**: data attributes on declarations (`@Route("/x")`), and `std.reflect`, which reads a program's own types, functions and
  attributes. `e.name()` on every enum, `E.variants()` and `E.fromName(s)` where the variants hold nothing.
- No script's text ends the process that compiles it: code nested too deep is an error at its place (`LYS-PAR0045`).
- Lyric-Script is built with Lyric 5.1.1.

### Tools (milestone S11)

- `lyric-script test` runs the `@Test` functions of a package's `src/` and `tests/`, or of the files and folders
  named: `--filter TEXT`, `--json`, and the rights of the scripts as `run` gives them. `@Test` takes a reason to
  skip and a timeout, `subtest` tells the parts of a test apart. Each file is a program of its own; a panic, an
  `exit` or the end of its time fails one test, and the others run.
- `lyric-script fmt` puts sources in one form without options of style; `--check` names the files that differ,
  `--diff` shows the changes, `-` formats standard input. Comments stay, and a text that would not say the same as
  its source is not written.
- `lyric-script explain LYS-SEM0941` says what a diagnostic's code means, without a code it lists them all.
- New diagnostics: `LYS-CLI0016` (a command line that does not fit `test`, `fmt` or `explain`), `0017` (a file the
  formatter leaves), `LYS-SEM0941` (a test that takes or gives something).

### Tools (milestone S12)

- A host debugs a script: `Vm.load(…, debug = true)`, then `Instance.debugger()` with breakpoints by file and line,
  steps into, over and out, `pause`, and the frames, variables, globals and parts of a value. A stop halts the
  call as a budget does; `Halt.Stop`. The C API does not debug yet. Without the option the bytecode is as
  before, but for its format number.
- `lyric-script dap` debugs a script from an editor that speaks the Debug Adapter Protocol: breakpoints, steps,
  `pause`, frames, variables and the values of names and paths from them, the script's output, and its exit code.
  The script runs in a process of its own; the rights are those of `run`, asked for in the launch (`allow`).
- New diagnostic: `LYS-CLI0018` (a message `dap` cannot read).

### What 1.0 fixes (milestone S14)

- `@NonExhaustive` marks an enum that a later release may add variants to: a `match` over it outside its package
  writes a `_` (`LYS-SEM0050`). The kinds of errors, keys, mouse and terminal events, signals, platforms and type
  kinds of `std` are so marked: `IoErrorKind`, `HttpErrorKind`, `DecodeErrorKind`, `CliErrorKind`,
  `TimeErrorKind`, `ParseErrorKind`, `KeyCode`, `MouseKind`, `TermEvent`, `TypeKind`, `Signal`, `Platform`,
  `Arch`. In the embedding API `Halt`, `StopReason`, `Value`, `Boundary` and the reload's fates are marked.
- A host takes what a script prints: `Vm.load(…, output = f)` and `lyrs_options_output` in C.
- A panic or an uncaught error in an imported module's initializer names that module's file.
