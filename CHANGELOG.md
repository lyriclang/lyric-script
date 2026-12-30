# Changelog

What each release changed for a user of Lyric-Script. The Lyric 4.x changelog up to 4.6 is
archived at [`docs/archive/4.x/CHANGELOG.md`](docs/archive/4.x/CHANGELOG.md).

## 1.0.0 — unreleased

Lyric-Script 1.0 is a new language of the Lyric family, written in Lyric 5, not an update of
Lyric 4.x: nothing of the 4.x toolchain carries over, and 1.0 has no tool that migrates a 4.x
program. The [guide](docs/guide/README.md) introduces it, the
[specification](https://github.com/lyriclang/lyric-spec/tree/script/spec) says what it is, and the
design is in [`design/v1/spec/`](design/v1/spec/).

### The language

- Statements run from top to bottom; `fn main`, where there is one, runs after them. A statement ends at the
  end of its line.
- `int` and `float`, `bool`, `char`, `string`; lists, maps, sets, deques, heaps, tuples, `Bytes` and `BigInt`.
- A field of a struct is written where the struct can be assigned: `p.pos.x += 1.0` is short for
  `p = p with { pos.x = p.pos.x + 1.0 }`, through a `var`, a `var` field of an object or an element of a list;
  the struct itself still never changes.
- An object, list, map or set that reaches itself prints: where it is being written further out it is
  `N { … }`, `[…]` or `{…}`, instead of a stack overflow.
- A literal of many elements — a list, a map, numbers or strings — compiles in time proportional to its length; a
  function too long for its instructions, some 20000 elements beside a loop, is refused (`LYS-SEM0943`).
- An iterator of the standard library prints its name alone, `SplitIter { … }`, not its state.
- Structs (values), classes (references), enums with values, interfaces with defaults, `extend`, generics,
  optionals, patterns in `match` and `let`, ranges, lambdas and trailing blocks, type aliases.
- Errors are values that are thrown; what a function throws is inferred, and `try`, `catch`, `defer` and
  `using` handle them. A panic ends the script with its frames.
- Tasks, task scopes, channels, semaphores, `select`, timers and coroutines, on one scheduler. No threads.
- Modules, packages with a manifest, path and git dependencies, a lock file, version lines and `[override]`,
  and dependencies in a single script's frontmatter. There is no registry.
- Attributes of one's own and reflection over a program's types and functions. `@NonExhaustive` marks an enum
  that may grow: a `match` outside its package writes a `_`.
- Lyric 5's forms where they mean the same; a form that Lyric-Script does not have is refused with what to
  write instead.

### Writing scripts

- `fn main`'s parameters are the command line: arguments, flags, options, the choices of an enum and a rest,
  with `--help` written from the `///` lines. An argument that does not fit ends the run before anything runs.
- One-liners with `-e`, `-n`, `-p`, `-F`, `--begin` and `--end`, and `-` for a script on standard input; there a
  module of `std` needs no `import`.
- The command literal `` $`git log {branch}` `` runs a program without a shell; the pattern literal `re"\d+"`
  is checked when the script compiles and matches in linear time.
- `"""` strings drop their lines' common indentation.

### The standard library

- Files, directories, `glob`, paths, the console, processes, the environment and signals, command-line
  declarations (`std.cli`) and log lines.
- Time: instants, dates, times, zones and patterns. Numbers and `std.math`, random numbers.
- Data: JSON, TOML, CSV, and typed reading and writing through `Codable`; Base64, hex and UTF-16, hashes,
  compression (gzip, zlib, deflate), SHA-2, SHA-1, MD5, HMAC and random bytes, URIs.
- Network: TCP, UDP, addresses and names, an HTTP/1.1 client and server. There is no `https`.
- The terminal: size, styles, keys, mouse and paste; however a run ends, the terminal is put back.
- Lists, ranges, sets and deques have the adapters of an iterator (`map`, `filter`, `sorted`, `groupBy`, …)
  and give a list; at an iterator they stay lazy. Regular expressions also at run time (`std.regex`).

### Rights and limits

- A script holds no right it is not given: `file`, `net`, `process`, `os`, `native` with `--allow`, or `-A`;
  a run from the command line always has `clock`. `--allow file=DIR` and `net=HOST:PORT` narrow a right.
- At a terminal a script that lacks a right is asked about: this run, always, or no. `lyric-script trust`
  manages the trust list, so that a trusted script runs without `--allow`.
- No script's text ends the process that compiles it: code nested too deep is an error at its place.

### Tools

- `run`, `check`, `clean`, and a bytecode cache. `update` and `lock` write lock files; `--offline` fetches
  nothing and `--locked` writes nothing.
- `lyric-script test` runs the `@Test` functions of a package or of the files named: `--filter`, `--json`,
  skips and timeouts, subtests.
- `lyric-script fmt` puts sources in one form without options of style, with `--check` and `--diff`.
- `lyric-script explain CODE` says what a diagnostic means.
- `lyric-script dap` debugs a script from an editor that speaks the Debug Adapter Protocol.
- `--json` writes diagnostics and test results as JSON lines.
- A name nothing declares and a member a type does not have come with the name meant; a member asked of an
  optional says how to reach it. A statement after a `return` is a warning (`LYS-SEM0073`).
- There are no lints yet: a manifest with `[lints]` is refused.

### Reload

- `run --watch` reloads a program when its files change, `run --reload` loads new versions in turn.
- A `var` of the same name and type keeps its value, objects of a changed class are rebuilt in place, and
  `@Migrate` changes the type of a `var`. A source that does not compile changes nothing.
- An `int` that becomes a `float` keeps its number, for a `var` and a field. The report names what did not
  carry over, each binding and field with the reason.

### Embedding in Lyric 5 and C

- The package `lyric_script` and the C library `liblyric_script`: load a script, call its functions, read a
  value, an error or a panic. A script in a host holds only the rights the host gives it.
- A budget for each call of fuel, time and memory: a halted call is resumed, given up (`cancel`) or
  aborted. What a call used and where it halted can be read.
- Modules of the host with functions, handles, structs, errors, maps and callbacks, with `@Requires`;
  `@ScriptApi` makes one from a Lyric 5 struct.
- Two handles are equal, and one key of a `Map`, where their class and the host's number are.
- Started calls and `step` for a host that must not block; a host function may answer later, and an
  answer of another type than it declares is refused to the host, the call still waiting.
- A host makes and holds objects of a script's classes, across reloads, and takes what a script prints.
- A panic and an error come with their frames as text and as values (function, file, line), a halted call too; of
  more than 100 frames the 50 innermost and the 50 outermost are kept.
- A load, and a reload, tell the warnings of their version (`Instance.warnings`, the report's `warnings`,
  `lyrs_instance_warnings` and `lyrs_reload_warnings` in C).
- A VM keeps the modules of the last 16 sources it compiled for loads to come, so that a host that reloads
  all day does not grow with every version.
- A panic in a function of the host's, its `output` too, is a panic of the script (`LYS-RT0902`),
  and the instance takes calls after it.
- A seed fixes the hashes of an instance; instances run in parallel on several threads.
- A debugger in the Lyric 5 API: breakpoints, steps, `pause`, frames and variables. The C API does not debug.
- Example hosts in [`examples/hosts`](examples/hosts).

### Distribution

- From 1.0.0 on every release has an archive for Linux (x64, arm64), Windows (x64) and macOS (arm64), holding
  `lyric-script` and its short name `lys`, with a `SHA256SUMS` beside them.
