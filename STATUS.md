# Status

The one file that changes often. It says where Lyric-Script stands, which milestone is open, and
how the work is done. The decisions live in [`design/v1/spec/`](design/v1/spec/) (areas 00–15);
the plan with sizes, artefacts and dependencies is
[`14-migration-und-umsetzungsplan.md`](design/v1/spec/14-migration-und-umsetzungsplan.md). The
Lyric 4.x status up to the 4.6 cut is archived at
[`docs/archive/4.x/STATUS.md`](docs/archive/4.x/STATUS.md).

## Where things stand

- **The design round is complete** (2026-10-28, lyric-script#1): areas 00–14, two probes.
- **Script character** (2026-11-18): area 15 decides five things that make Script its own language for quick work — `main`'s signature as the command line, a process literal `` $`…` ``, `-e`/`-n`/`-p`, a checked regex literal `re"…"` as a `Pattern`, indentation dropped from `"""` strings; clocked to S10, S11, S12.
- **Script usability** (2026-12-10): a review of the plan against the role "terminal scripts first" (00 Z1) —
  area 15 extended (C1–C3 made precise, C6–C9 new), 01 S1/S4, 07 Top and 12 changed with their dates. The
  adapters stand at the collections and answer lists (C6); the programs of 02 are the acceptance, in the text
  15 writes (C7); a trust list, own `-e` text unasked, clock and random free at a terminal (01 S4, the right
  class `clock`); statements run before `fn main`. All of it, with `regex` and the `Json` enum pulled from S10,
  is a milestone of its own, **SC**, between S7 and S8 (14, "SC — Slices"); it is built.
- **The 4.x line ends**: tag `v4.6-final` and branch `archive/4.x` hold the C# toolchain and the
  .NET VM; `main` is Lyric-Script 1.0 in development, written in Lyric 5, version `1.0.0-dev`.
- **S0 done** (2026-10-28, lyric-script#2, tag `s0-complete`): `lyric-script --version` built and run in CI on every Tier 1 target against Lyric 5 `c2e88a96`.
- **S1 done** (2026-10-28, lyric-script#3, tag `s1-complete`): the VM core runs hand-written
  bytecode in CI on every Tier 1 target; measurement point 1: **4.3×** 4.6 (target 5×, missed by
  less than 2× — no re-cut; the call path is the first lever before measurement point 3; V3 stays
  A').
- **S2 done** (2026-10-28, lyric-script#4, lyric-spec#382, tag `s2-complete`): `lyric-script run
  hello.lyrs` in CI on every Tier 1 target — lexer, parser, checker and code generator for the
  core, diagnostics as text and JSON, the bytecode cache; measurement point 2: warm 1.36 ms, cold
  1.66 ms (targets 10 and 50 ms).
- **S3 done** (2026-10-29, lyric-script#5, lyric-spec#384, tag `s3-complete`): the type system
  complete — optionals, definite assignment, tuples, enums with payloads and `match`, function
  values, interfaces, generics with descriptors as values of the VM, equality and the Debug form
  without a list, `with`, `Self` and static members, associated types, the literal protocols,
  generic extend blocks; 191 tests, 115 conformance cases. Three bugs since S3g found and fixed
  on the way, and one silent choice (05 §3 rule 2).
- **S4 done (2026-10-29)**: errors and control — throwing and the error path through the VM's
  frames, an error's record and `e.backtrace()`, inferred thrown sets with a written `throws` as a
  contract, `try?`/`try!`/`try … catch`, the rules among clauses and a match over a clause's set,
  `defer` and `using` with suppressed errors, labels, `do … while`, `never` and the prelude's
  panics; 245 tests, 165 conformance cases. Found on the way: a copy at a scalar handed it to an
  interface parameter as a reference (since S3g).
- **S5 done (2026-10-29)**: modules and packages — a program of modules below the entry's folder
  or a package's `src/`, the three forms of import and `pub import`, `private` per file and
  `internal` per package, types through modules, `fn main`; `lyric-script.toml` with path and git
  dependencies, the lock with commits and content hashes, minimal version selection, `[override]`,
  `update`, `--offline`, `--locked`; a script's frontmatter dependencies; rights from imports with
  `--allow`, `-A` and the question at a terminal; 278 tests, 230 conformance cases, bytecode
  format 9. Found on the way: loops over `Map.keys()` ordered per run, a lambda of no value that
  never ran (since S3e), `run` taking a cached module before the loader's errors (since S5a).
- **S6 done (2026-10-29)**: coroutines and tasks — tasks on VM frames with a cooperative scheduler
  per run, the top level a task scope; coroutine functions, generator lambdas, `sequence`, `for`
  over a coroutine, `close()` and `using`; `cancel`, `spawnDetached`, `TaskScope`, a task's status
  with its values; channels, semaphores, `select`; time — `Duration`, `sleep`, `Timer.after`,
  `withTimeout`; `readLine()` on a Lyric 5 task. 344 tests, 331 conformance cases, bytecode format
  19; `examples/concurrent/pipeline.lyrs` runs in CI. Found on the way: `join` took the first task
  spawned, not the first to fail; coroutines never equal to themselves; the lambda lookahead blind
  to `<…>` (since S3); the conformance runner without a timeout.
- **S7 done (2026-11-09, lyric-script#9, lyric-spec#393, tag `s7-complete`)**: the std core — lists,
  iterators, maps and sets, strings and formats, numbers with `BigInt` and `Bytes`, I/O and files,
  processes, environment and time, the batteries `test`, `csv`, `log`, `cli`; the VM's call path.
  Measurement point 3: **5.18×** 4.6 over the bench suite (ratchet ≥ 5× holds); cold `hello` 30 ms on
  the release build (≤ 50 ms). The target programs terminal tool and automation (02) run in CI on
  every Tier 1 target (`examples/targets`). 382 tests, 865 conformance cases, bytecode format 47.
  The release build compiles every target program since Lyric 5.1.1 (P48, closed).
- **Open milestone: S10**, the rest of `std`; S8 (security and embedding), S9 (hot reload) and SC, the script
  character (inserted 2026-12-10), came before it. The maintainer set CONTRIBUTING's seven days aside for SC (2026-12-10).
- **Lyric 5.0.1** (2026-12-10): the tree builds against the stable release, not a pinned commit —
  `lyric.toml` names `toolchain = "5.0.1"`, `lyric5.pin` the version, CI fetches the release's archive.
  Ported: `:: [I, J]` to `:: I & J`, `toBytes()` to `bytes()`, checked arithmetic and bit functions from
  `std.math`, the f-string helpers through `Format.format`. 382 tests pass (debug build, Windows). **Not
  yet seen:** the release build. CI on the four targets is green (2026-12-14).

## Milestones

| M | Name | Size | State |
|---|---|---|---|
| S0 | Cut and scaffold | M | **done** 2026-10-28 |
| S1 | VM core | L | **done** 2026-10-28 |
| S2 | Front-end core | XL | **done** 2026-10-28 |
| S3 | Type system complete | L | **done** 2026-10-29 |
| S4 | Errors and control | M | **done** 2026-10-29 |
| S5 | Modules and packages | M | **done** 2026-10-29 |
| S6 | Coroutines and tasks | L | **done** 2026-10-29 |
| S7 | std core | XL | **done** 2026-11-09 |
| SC | Script character (inserted 2026-12-10) | L | **done** 2026-12-17 |
| S8 | Security and embedding | L | **done** 2026-12-17 |
| S9 | Hot reload | L | **done** 2026-12-21 |
| S10 | std rest | L | **done** 2026-12-28, CI to confirm it on every target |
| S11 | Tools I | L | **done** 2026-12-28 in the cut of 1.0 (`test`, `fmt`, `explain`) |
| S12 | Tools II | XL | **done** 2026-12-28 in the cut of 1.0 (breakpoints, `dap`), CI to confirm it on every target |
| S13 | Distribution | M | in the cut of 1.0 built 2026-12-28 (archives per target); not yet run on GitHub |
| S14 | Migration, spec, guide | L | **done** 2026-12-29 in the cut of 1.0 (what 1.0 promises, guide, spec), CI to confirm it on every target |
| S15 | Release 1.0.0 | M | — |

Sizes are sessions, not dates: S days, M 1–2 weeks, L 3–4 weeks, XL more. A milestone more than
100 % over its size is re-cut here (CONTRIBUTING, scope check).

### S1 — done

| Slice | State |
|---|---|
| S1a the instruction set | done — the opcode enum folds into one jump table (checked on the pin) |
| S1b modules, functions, types, the structure check | done |
| S1c the text assembler and disassembler | done |
| S1d the interpreter | done — two register stacks, the VM's own frames, the script's panics with frames, `execute` on a task |
| S1e objects | done — `HeapRef`, `ScriptObject`, `ScriptString`, one `nil` |
| S1f the fuel scaffold | done — a loop stops at the same backward jump |
| S1g `lyric-script asm` | done |
| S1h measurement point 1 against 4.6; decide V3 | done — 4.3× (fib 3.2–3.5×, loop 6.0×, objects 4.0–4.2×); target 5× missed by less than 2×; V3 stays A' ([`bench/README.md`](bench/README.md)) |

Exit criterion: hand-written bytecode runs in CI on every Tier 1 target; measurement point 1 recorded.

### S2 — done

| Slice | State |
|---|---|
| S2a the delta chapters 01/02, the case format, the runner | done for the core — lyric-spec#382 (chapter 1, chapter 2's core, the format, the runner, 16 cases); CI runs the suite at `spec.pin` |
| S2b the lexer | done — Lyric 5's tokens and codes, the line end as a token (09 NL; `>` and `>>` kept out of rule 2) |
| S2c the parser | done for the core — `lyric-script check` parses; nesting bounded at 128 and chains at 2000 links (S10i) |
| S2d names and types (core) | done — the checker for the core; `LYS-NYI0001` names what later milestones build |
| S2e code generation | done — one pass per function, registers Lua's way; the VM gains globals, natives and the core's missing operations; `lyric-script run` |
| S2f diagnostics | done — rustc's text form with columns in characters, Lyric 5's JSON events with `--json`, every code in the catalog |
| S2g `run` and the bytecode cache | done — `run`, `lyric-script x.lyrs`, `--json`, the cache in the user's cache directory (Lyric 5's place), `clean` |
| S2h measurement point 2 | done — warm 1.36 ms, cold 1.66 ms (release, median); both targets hold ([`bench/startup/README.md`](bench/startup/README.md)) |

Exit criterion: `lyric-script run hello.lyrs` in CI on every Tier 1 target; measurement point 2 recorded.

### S3 — done

| Slice | State |
|---|---|
| S3a optionals | done — Lyric 5 §3.1–3.3 with its codes; every value has a slot shape (11 V2: `?int` two scalar slots, `??int` three, a `?T` of a reference the reference with `nil`); results of several slots; narrowing ends at a write; ten cases in the delta's 03 |
| S3b definite assignment, empty literals | done — Lyric 5's definite assignment (`SEM0018`), a global takes its value where declared (`SEM0903`); `var x = null` takes the type of the first use that fixes one (two passes, the first quiet); `[]` and `[:]` take the same way with S7. Follow-ups of S3a: narrowing behind `break`/`continue` and in a value `if`, `==` on optionals. Own codes moved to 0900 (P9) |
| S3c tuples | done — Lyric 5 §6 rules 1–5: labels outside the type, `t.0`/`t.x`, `let (a, b) = t` nested and with `_`; in the VM a tuple is its elements' slots in order, inline. Equality and display with S3h, `for ((a, b) in …)` with S7 |
| S3d enums with values, `match`, patterns | done — tuple and struct variants, `.Variant` where the position names the enum; an enum with payloads is a reference (an object per variant, the tag its first scalar), so it holds itself without a box; `match` as statement and value, Lyric 5's patterns (type patterns with S3f, array patterns with S7), coverage with a witness (Maranget), unreachable arms; patterns in `if let`, `while let`, `let … else`. Arms stand apart by `,` or a line end (P10) |
| S3e function values | done — `fn(A) -> R`, lambdas in three forms (trailing blocks with `it` or named parameters), functions, statics and bound methods as values, calls through values (`call.v`, new); captures: a `let` copied, a `var` in a box made at its declaration, so fresh per loop pass; local `fn` calling itself. Without `throws` until S4 |
| S3f interfaces | done — declarations, defaults (their `this` the interface value), parents, conformance in a list or `extend` (also on `int`, `string`), `by`; an interface value is the conformer's reference or a box; each descriptor carries its slot table and interfaces (format 2), `call.i`, `is.t`, `is.i`; `Any`, `is` with narrowing, type patterns, `sealed`. `Self`, statics, associated types, object safety with S3g |
| S3g generics | done — generic functions (inference, constraints, written type arguments) and types; copies per shape: one shared by VM-object types (constraint calls through the value's table), one per other type. `Self`, statics through a type parameter, associated types, object safety and a generic function as a value go with the descriptors to S3i |
| S3h synthesis, `with` | done — `==`/`!=` on structs, enums, tuples and optionals without a list when every part compares, a class only as an `Identity` (one synthesized function per type); the Debug form given unasked to `{x}` and `println` for every value but the scalars and strings; `with` as Lyric 5 §2.5 has it, paths into held structs, a path after a whole replacement as Lyric 5's stores. `Hashable` with the collections (S7) |
| S3i runtime descriptors | done — every type has a descriptor, a value of the VM: a shared copy gets its arguments' (hidden parameters, or its receiver's) and builds the exact type, a lambda of it holds them, a generic function is a value; values print through their table. `Self` and static members (`static fn`, `static let`), associated types (answers, defaults, bounds, paths, fixations, the value form `Iterator<Item = int>`), the literal protocols, generic extend blocks with conditional conformance, one method set (two defaults of one name: `LYS-SEM0043`; before, the first was taken in silence) and the qualified call `I.m(x)`. Found on the way: three bugs since S3g (a shared copy built `Pair<Any>`; a constrained parameter handed on said `SEM0028`; a lambda of a shared copy erased `T`). With S7: a generic type's constant, blocks on one instance, on built-in constructors and blanket blocks, one name implemented apart per interface (05 §3 rule 4) |

Exit criterion: generic code and interfaces in scripts, in CI; the delta's chapter 03 with its cases.

### S4 — done

Errors and control (plan 14, S4): VM exceptions, inferred error sets, a written `throws` checked,
`try?`/`try!`/`try … catch`, `catch (e in […])`, `defer`/`using`, `loop`/`break value`, `never`
(05). The slices are made precise in 14 ("S4 — Slices").

| Slice | State |
|---|---|
| S4a throwing and the error path | done — `throw` (a statement, and an expression of type `never`, which now fits every type), the `try` block with typed clauses and the clause without a type; the VM's `throw` and a region table per function (format 4); an error leaves frame after frame to the first region that covers it; one no frame takes is reported through its `message()` and `cause()` in the same run, `error:`/`caused by:` and its frames, exit 1. `Error` and `Exception` in the prelude (from S4b), `LYS-SEM0030`, `LYS-SEM0036`. Found on the way: a copy at a scalar handed it to an interface parameter as a reference (since S3g) |
| S4b the error's record | done — an error keeps where it was first thrown (the frames as functions and instructions, text only when asked); a region's second register receives it, `rethrow` carries it on — `throw e` of a clause's own binding, and an error no clause takes; `e.backtrace()` at the binding (`?Backtrace` of the prelude), only there (`LYS-SEM0012`), the type's own member first; the report shows the first throw's frames. Format 5. `e.suppressed()` with the arrays (S7) |
| S4c thrown sets | done — each function's set inferred after the bodies, to a fixpoint over the calls (`throws.lyr`): its `throw`s and its calls' sets less what its clauses take; a function value throws anything, an interface member what it writes or else what its implementations throw (P14); the clause binding's rethrow throws what reached the clause (K7). A written `throws` is a contract (`LYS-SEM0034` naming type and line), an implementation within its member's (`LYS-SEM0042`), `LYS-SEM0137`, `LYS-PAR0049`; the mark `try e` changes nothing; the lint `unmarked-throw` with the lints (S11) |
| S4d expression forms, clause rules | done — `try?` (not flattened; `LYS-SEM0140` over no value), `try!` (panic `LYS-RT0010` with the error's message; op `panic.c`, format 6), `try e catch (x: A) v` lowered onto the block form, the nearest `try` takes a clause; the set clause `catch (e in [A, B])`; `LYS-SEM0035`, `LYS-SEM0141`, `LYS-SEM0142`, `LYS-PAR0050`, `LYS-PAR0051`; a `match` over a clause's set covers the set (K7, checked after inference). Deviation: the binding stays an `Error` where one type reaches (Lyric 5 M5-6) |
| S4e `defer`, `using` | done — lowered to `TStmt.Finally`, the rest of the scope the region (value blocks too); the defer on every way out: at the end, on the error path under a region whose errors are suppressed into the first (op `suppress`, format 7) before the first goes on, and at `return`/`break`/`continue` as a copy outside its own region (a gap in it); a `return`'s value taken first; the report's `suppressed:` lines. `using let` closes a `Closeable` (`LYS-SEM0143`, `LYS-PAR0052`); a dropped `Closeable` warns (`LYS-SEM0144`). A jump out of a defer's body is refused (`LYS-SEM0904`, P15) |
| S4f control and `never` | done — labels before `loop`/`while`/`do`/`for` (and a `loop` where a value stands), `break outer value`, `continue outer` (`LYS-SEM0101`, `LYS-SEM0102`, `LYS-SEM0103`); `do { … } while (c)`; `never` only as a return type (`LYS-SEM0145`), a `never` function does not return (`LYS-SEM0146`); `panic`, `assert { }` (quotes its condition, builds its message only on failure), `unreachable`, `todo` (RT0008/0011/0012/0013). Found: a `return` of what does not return emitted a `ret` of the wrong shape; `never` as an operand (`b || panic(…)`) was refused |

Exit criterion: the error examples run; exit codes 1 and 101.

### S5 — done

Modules and packages (plan 14, "S5 — Slices"): a file is a module, imports, globals, the path
rule, the prelude, `lyric-script.toml`, the lock, Git and path dependencies, frontmatter
dependencies, rights classes from imports (07).

| Slice | State |
|---|---|
| S5a modules of one root | done — a program is its entry and the modules its imports reach below the entry's folder (`LYS-RES0003`), read once and ordered depth first (`LYS-RES0005` names the cycle); each module's declarations under their own key, every name looked up through the module's view; the three forms of import and `pub import`; `private` on a function (`LYS-RES0009`), a name bound once (`LYS-RES0001`), `LYS-RES0004`, an unused import (`LYS-SEM0072`); only the entry runs its statements, an imported module's `let`/`var` are globals filled first, its other statements warned (`LYS-SEM0905`); diagnostics name their file; the cache keys a program by all its files. Found: three loops over `Map.keys()` (`LYS-SEM0042` from S4c among them) ordered differently per run once a map holds more than about eight entries |
| S5a2 types through modules, namespaces, the entry | done — the entry keyed like any module, so a name hiding the prelude's warns (`LYS-SEM0153`) and a builtin type's name is refused (`LYS-RES0011`); a type through its module (built, generic, variants, statics); `private` on types, fields and methods, a type with a private field built in its file alone (`LYS-RES0009`); members without a word public; exact file names on every platform (`LYS-RES0003`), a name that is also a submodule (`LYS-RES0012`); `fn main` the entry of a script without statements, its `int` the exit code (`LYS-SEM0906`, `LYS-SEM0021`); a frame of an imported module names its file (format 8, P16). Found: a lambda whose body is a call of no value never ran it (since S3e) |
| S5b manifest | done — `lyric-script.toml` (`[package]`, path `[dependencies]`) read through `std.toml`, its faults at their lines (`LYS-PKG0001`–`0005`, `LYS-PKG0009` exits 2); with a manifest Lyric 5's path rule (`app.a.b`, `app` = `src/lib.lyrs`), imports from declared packages only (`LYS-RES0014`); `run`/`check` without a file in a package (`LYS-CLI0005`); `internal` package-wide. The loader moved to `src/loader.lyr` |
| S5c1 git dependencies | done — a tag, a branch, a commit or HEAD's branch of a repository, its URL in its normal form, through the user's cache (a bare clone per repository, a checkout per commit, `git` as a process); `--offline`; `LYS-PKG0006`, `LYS-PKG0007` (exit 2) |
| S5c2 the lock | done — `lyric-script.lock` with commit and content hash (`h1:`), a locked revision read at its commit and checked (`LYS-PKG0008`), `--locked` (`LYS-PKG0011`), `lyric-script update [package…]` (`LYS-CLI0006`). Found: `run` took a cached module before the loader's errors were reported (since S5a) |
| S5c3 versions, overrides, content | done — version lines and minimal version selection over the versions read on the way, `[override]` with a folder, package cycles (`LYS-PKG0010`), `include`/`exclude` for a git package's content (a module outside it is not there), `update` raising a root tag within its line |
| S5d a script's frontmatter | done — `[dependencies]`, `[override]` and `toolchain` in a script's `---` frontmatter, its own modules by the path rule and its dependencies by their names; resolved at the first run and kept in a lock in the cache under the frontmatter's hash; `lyric-script lock tool.lyrs` writes `tool.lyrs.lock` beside it |
| S5e rights from imports | done — the classes `file`, `net`, `process`, `os`, `native`; each import of a module of a class asks for it, recorded with its place in the bytecode (format 9); `run` checks before the start: `--allow`, `-A`, the one question at a terminal, else `LYS-CAP0001` for all at once (exit 2); the table for `std` provisional until S7, `LYRIC_SCRIPT_RIGHTS` its stand-in in tests. Found: lyriclang/lyric#624 (an ICE of `?? null`) |

Exit criterion: a script project of several files with a Git dependency; a single script with
frontmatter. Met by the suite's package cases, which CI runs on all four
platforms (the runner builds the git repositories), and by `examples/project` and
`examples/scripts/square.lyrs` as steps of CI. Clocks elsewhere: the prelude's `eprintln`,
`readLine`, `args`, `exit` and the fixed rights table (S7); scopes on rights and host rights (S8);
`[lints]`, `test`, the note of a local hiding a module (S11).

### S6 — done

Coroutines and tasks (plan 14, "S6 — Slices"): tasks on VM frames, a scheduler per instance,
generators, `spawn`/`await`/`TaskScope` (the top level), channels, `select`, `sleep`, `Timer`,
`Semaphore`, cancellation, `withTimeout`, I/O through Lyric 5 tasks (07, 11).

Exit criterion: a concurrent example — `examples/concurrent/pipeline.lyrs`, a step of CI on all
four platforms. Clocks elsewhere: `Coroutine :: Iterator`, `os.signals`, `IoError` for `readLine`,
tasks and coroutines as interface values (S7); embedded waits, the budget's halt with tasks,
callbacks from natives (S8). Open: P17.

- **S6a done** — tasks in the VM: `spawn { }` → `Task<T>`, `await()`, `status()`, `yieldNow()`;
  a cooperative FIFO scheduler per run; the top level a scope (every task awaited, the first to
  fail by end order ends the run: exit 1, a panic 101); a deadlock panics (`RT0018`). Bytecode
  format 10. Cancelling the siblings on the first failure: S6c.
- **S6b1 done** — coroutines: contexts of their own within the pulling task (a wait parks the
  task), coroutine functions, `yield`, `return` as the result, `next()`, `result()`, `isDone()`;
  bytecode format 11.
- **S6b2 done** — generator lambdas (types from the place, or inferred by a quiet first pass),
  `sequence { }`, `for` over a coroutine; the lambda lookahead takes `<…>` as brackets.
- **S6b3 done** — `close()` throws `Cancelled` at the parked yield (defers run, a defer's error
  comes out), `using`, a `yield` in a called function met at run time, a coroutine an identity;
  bytecode format 12. Tasks and coroutines are no interface values until S7. Open: P17.
- **S6c1 done** — `task.cancel()`: a cancelled task's waits throw `Cancelled`; the top level's
  first failure cancels the others; `spawnDetached { }`; bytecode format 13. The conformance runner
  has a timeout of 60 s a call.
- **S6c2 done** — `TaskScope`: `new`, `spawn`, `close()` waits and throws the first failure,
  `cancel()`; bytecode format 14.
- **S6c3 done** — `TaskStatus<T>` with the value, the error or the `PanicInfo`; `isDone()`;
  bytecode format 15. S6c (cancellation and scopes) complete.
- **S6d1 done** — `Channel<T>` (send, recv, close, `ChannelClosed`), `Semaphore`; bytecode
  format 16.
- **S6d2 done** — `Select.on(c) { }.on(…) { }.run()`, prelude source over three VM intrinsics;
  bytecode format 17.
- **S6d3 done** — time: `Duration`, `sleep`, `Timer.after`, a select's timeout, `withTimeout`;
  the run waits for its earliest timer; bytecode format 18. S6d complete.
- **S6e done** — a native that waits runs on a Lyric 5 task while the script's task waits;
  `readLine()` the first; bytecode format 19. The conformance runner gives `stdin:`.

### S7 — open

std core (plan 14): the native core types (`T[]`, `Map`/`Set` in insertion order, `string`,
`BigInt`, `Bytes`); `core`, `iter`, `collections`, `string`, `fmt`, `math`, `io`, `fs` + `glob`,
`path`, `process`, `os`, `time`, `random`, `test`, `cli`, `log`, `csv`; the rights table; the cost
rules (12). Exit criterion: the target programs, a terminal tool and an automation, run;
measurement point 3, the bench suite at ≥ 5× 4.6. Slices (plan 14, "S7 — Slices"): S7a std as
Script modules, S7b lists, S7c iterators, S7d maps and sets, S7e strings and formats, S7f numbers,
`BigInt`, `Bytes`, S7g I/O and files, S7h processes, environment, time, S7i batteries, S7j the
VM's call path, S7k measurement point 3.

- **S7a done** — `import std.<m>` from Script sources in the binary (`std/`, `comptime embed`), a
  package of their own; the prelude a file too; natives of the std as `__module_name(…)` in a
  function whose signature is theirs; `std.os` (`env`), `std.fs` (`exists`); the rights table
  fixed, `LYRIC_SCRIPT_RIGHTS` retired; bytecode format 20. The conformance runner reads
  `stderr-has:` of a rejected case.
- **S7b1 done** (S7b split in three) — lists: `T[]` native in the VM, its elements' slots apart;
  literals, indexing with the bound (`LYS-RT0003`), `length`/`push`/`pop`, a `for` over a list,
  the Debug form; bytecode format 21.
- **S7b2a done** (S7b2 split in two) — `extend<T> T[]`; the list's methods (in the prelude, or
  written by the checker per element type where they compare), `+`, `*`, `in`, `==`, slices; a
  walk over a list panics after a change of its length (`LYS-RT0016`, Lyric 5's), which S7b1 got
  wrong; bytecode format 22.
- **S7b2b done** — `^n` and open ranges in a list's brackets; `var xs = []` typed by its first
  use; `e.suppressed()`; bytecode format 23. Found: the first pass of 03 Leer left stale
  synthesized functions (an empty line for a struct's Debug form, since S3b/S3h). Moved to S7c
  with generic interfaces (P18): `FromArrayLiteral`, a list as an interface value.
- **S7b3 done** — list patterns `[a, b]`, `[first, ..rest]`, `[a, .., z]` with their coverage by
  lengths; `Index<K>` moved to S7c with the generic interfaces (P18). **S7b complete.**
- **S7c1a done** (S7c1 split in two) — generic interfaces: `interface I<T>`, `:: [I<int>]`,
  `T :: [I<int>]`, `I<int>` as a value's type, parents at the arguments, generic conformers at
  their parameters (P18, the first half). S7c cut in plan 14: c1 generic interfaces, c2
  `Index<K>` and `FromArrayLiteral<T>`, c3 values without descriptors as interface values, c4
  iterators, c5 `std.iter`.
- **S7c1b done** — `Self` and default members in a generic interface; each conformer's table holds
  the default's copy at its instance's arguments. **S7c1 complete** (P18 built).
- **S7c2 done** — `Index<K>`/`IndexSet<K>` for one's own types (`x[k]`, `x[k] = v`, `x[k] op= v`),
  `FromArrayLiteral<T>`; associated types in a generic interface read at its template.
- **S7c3 done** — a list as an interface value (a box whose type is an entry for its element:
  `Any`, `is int[]`, Debug through the table), `extend<T> T[] :: [I]`; tasks, coroutines,
  channels moved to S7c4.
- **S7c4a done** (S7c4 split in three) — `Iterator`, `Iterable`, `for` over any of them (a
  Closeable one closed), `T[] :: Iterable`. Found: a script's own `Iterator` broke the prelude
  (interfaces classified in the wrong module, since S3i).
- **S7c4b done** — `Coroutine :: Iterator`; tasks, coroutines, scopes, channels, semaphores as
  interface values in a box; the S6 pins retired with their rule.
- **S7c4c1 done** (S7c4c split in two) — generic methods of generic owners (a gap since S3: `fn
  map<U>` in `Box<T>` never worked); generic members of interfaces with `Self`.
- **S7c4c2 done** (cut again) — `FromIterator<T>`, `collect()` in a blanket block as Lyric 5
  has it, blanket blocks with members, Lyric 5 §9.2 rules 2 and 4 (the position binds; type
  arguments at a method). Found: instance keys were the shown names (`Pair<B, A>` and
  `Pair<A, A>` one instance — since S3).
- **S7c4c3a done** (S7c4c3 split in two) — blanket conformances (05 §13 rule 8: every iterator
  an `Iterable`), static members of blanket blocks. Found: an answer's bound was asked before the
  rest of its list stood (since S3i); codegen passed an unresolved expression silently.
- **S7c4c3b done**, and with it **S7c4** — blocks on one instance, a list of a type parameter as
  an interface value, every type a blanket block reaches with its table. Found: a forward
  `Box<int>` was SEM0026 (since S3g); `fn f<T>(xs: T[]): Any` crashed at run time, silently
  compiled; a conditional conformance held at run time for every instance (since S3i).
- **S7c5a done** (S7c5 cut in three) — `Equatable` as an interface: `==` over a type parameter,
  a type's own `equals`, classes through `:: Equatable` or `:: Identity`, the comparing list
  methods in the prelude. Found: an initializer of a generic type at a `Box<T>` parameter was
  checked against the open `T` (since S3g).
- **S7c5b done** — `Ordered`, `TotalOrder`, `Ordering`: `<` … through `compare`, over a type
  parameter too, the synthesized order of a type that lists it, `float` totally ordered (Fl).
- **S7c5c1 done** — default type arguments (P20): `interface Add<Rhs = Self>`, `Coroutine<Y>`
  through the prelude's `R = void`.
- **S7c5c2 done** — the operator interfaces: `a + b` on a type of the program through `Add<B>`,
  `-a` through `Neg`, `a += b` derived, over `T :: [Add<Out = T>]`.
- **S7c5c3 done** — `++`/`--` as expressions, `Contains<T>` for `in` (the needle first). Found:
  a conditional conformance to an instance of a generic interface held for every instance (since
  S7c1). Stale NYI clocks sharpened.
- **S7c5d done** — several members of one name: by count, per conformance block
  (`LYS-SEM0122`), per instance of a generic interface (chosen by the arguments' types); each
  instance its own slots and its own answers; `int :: Add<float>` and the like. Found: a default
  did not widen a count (since S2d).
- **S7c6a done** — `a..b` and `a..=b` as values (`Range<T>`, `RangeInclusive<T>`), walked by a
  new iterator each time; `DoubleEnded`, `sizeHint`, a list's iterator from both ends.
- **S7c6b1 done** — `std.iter` with the adapters, loaded where a program names one. Found: a
  generic type's initializer at a named position took no field default (since S3g).
- **S7c6b2 done** — the terminators of every iterator. Found: a copy's text of an optional or a
  tuple broke the code generator (since S3i).
- **S7c6c1 done** — `Clone` and `Default`, synthesized; `cycle()` (P23). Found: a synthesized
  member through a constraint over an object was LYS-ICE0001 (since S7c5a).
- **S7c6c2 done** — the sorts (the VM's for scalars and strings), `binarySearch`,
  `partitionPoint`, `join`, `List<T>` statics, `sorted`/`sortedBy`.
- **S7c6d done — S7c6 done** — the placeholder `_` among type arguments; an initializer's
  written type arguments, which did not parse.
- **S7d1 done** — `Hashable` and `Hasher` (SipHash in the VM), synthesized; an `Identity` object
  by its number.
- **S7d2 done** — `Map` in `std.collections` (the VM keeps where each hash lies), the map
  literal, `for` and `let` taking values apart. Found: an expression body of no value never ran
  (since S2d); `==` over a generic type's own `equals` answered wrongly and held where a
  conditional conformance did not (since S7c5a); a static's written type arguments were dropped
  (since S6d1); `let P { x, y } = p` was refused (since S3d).
- **S7d3 done** — `Set` over a map's keys, the set operations; `groupBy`, `toMap`, `toSet`.
  Found: an argument in a generic body took no type where the receiver's argument names the
  body's parameters (since S7c5a); `Box<T[]>`'s Debug form in a generic body broke the code
  generator (since S7c4a) — fixed for object arguments, open for `int` (clock S7d4).
- **S7d4 done — S7d done** — `Deque` and `Heap`; `import std.collections` (P28); the
  `Box<T[]>` form at `T = int` (the instance's own form was built for objects).
- **S7e cut in four** — e1 the members of `string` and `char`, e2 `split`/`lines` and `Parse`,
  e3 `Display`/`Debug` and `StringBuilder`, e4 format specs and `std.fmt` with variadic
  parameters (Lyric 5 08 §1: no plan line until now, so no clock).
- **S7e1 done** — the members of `string` and `char`, `Pattern` over a string and a char. Found:
  `xs * n` of a negative `n` was RT0008 for Lyric 5's RT0007 (since S7b2a); a program's own `Map`
  was RES0011 (since S7d2); a parse error in the prelude dropped its declarations silently; an
  `extend` on a function type was taken without effect (now NYI, clock S7e2); a copy walked an
  `else if` chain one frame per link (a 30-arm match broke the unit tests' stack); a 400-arm
  match crashed the code generator, a 400-link `else if` chain the checker (now PAR0045).
- **S7e2 done** — `split`, `lines`, `Parse`; blocks on function types, optionals and tuples at
  fixed types (Lyric 5 05 §13 rule 6), `fn(char) -> bool` as a pattern.
- **S7e2c done — S7e2 done** — blocks over a shape of their parameters (`extend<T> ?T`,
  `extend<A, B> (A, B)`, `extend<A, R> fn(A) -> R`), conditional conformances, defaults.
- **S7e3 cut in two** — a `StringBuilder`, `Display`/`Debug`, escaped Debug forms, every value
  a `Debug`; b tuples' `Display`, `{x}` of a type parameter through a text slot.
- **S7e3a done** — `StringBuilder`, `Display`, `Debug` (synthesized for every value, a type's own
  where it lists it), escaped Debug forms. Found: a void task's status did not print once
  anything printed through a table (since S6a; the void value is now `()`); a character literal
  in an f-string's hole, `'"'`, broke the lexer (since S2c); printing a builder was an ICE
  (now `<StringBuilder>`, as a task prints).
- **S7e3b done — S7e3 done** — a text slot: `{x}` of an interface value and of a type
  parameter in a shared copy prints a `Display`'s `show()`, a string itself; tuples of
  `Display`s, lists, maps, sets and deques are `Display`s; `StringBuilder.append`. Found: a string
  in an interface value printed quoted alone, against spec 05 rule 9 (since S3i); S7e3a's `{x}` of
  a generic class's own `Display` printed empty (a copy made before its body was checked).
- **S7e4 cut in three** — a variadic parameters and `xs...`; b format specs in f-strings, checked
  (`LYS-SEM0164`), the scalars through Lyric 5's own formatting, `Format`; c `std.fmt.format`.
- **S7e4a done** — variadic parameters `xs: T...` and the spread `xs...` (`LYS-SEM0024`,
  `LYS-SEM0166`); a function value of a variadic function takes the array, as Lyric 5's.
- **S7e4b done** — the format language in f-strings through Lyric 5's own formatting, checked
  where it is written (`LYS-SEM0164`); `Format`, the scalars conform; a spec read at run time
  panics in Script (`LYS-RT0008`), not in Lyric 5.
- **S7e4c done — S7e4 done — S7e done** — `std.fmt.format(template, args: Display...)` in Script,
  Lyric 5's panics. Found: the module named a `std.iter` adapter, which the CLI loader pulled in
  and a module compiled alone did not have.
- **S7e4d done** — the clocks S7e left: an unknown member of a `bool`, a `char`, a tuple, an
  optional or a function value is `LYS-SEM0012`, no longer NYI; `[null]` prints.
- **S7f cut in six** — f1 the number tower, constants at a scalar's name, `+% -% *%`, `clamp`;
  f2 `std.math`; f3 `From`/`Into`; f4 `BigInt`; f5 `Bytes`; f6 `std.random`.
- **S7f1 cut in three, S7f1a done** — an interface's parent list is a constraint on `Self`
  (Lyric 5 05 §8 rule 7): `Add<Out = Self>` through `T :: [Ring]` makes `a + b` a `T`; a
  conformer takes such a parent along and answers as it is fixed. Found: the parent was read with
  no `Self`, `Add<?>` (since S7c5c1). Then b the tower, c `clamp` and `sum`/`product` over `Num`.
- **S7f1b done** — the number tower: `Num`, `Signed`, `Integer`, `Float`, `int` and `float`
  conforming; `int.max`. Found: a script's own interface named as a prelude one was made a
  constraint only by the prelude's parents (since S7c4a).
- **S7f1c done — S7f1 done** — `clamp`; `sum` and `product` over `Num`, in the tower's file. Found:
  a default generic over `Self` got a scalar's receiver boxed, faulty bytecode or wrong registers
  (since S7c1b).
- **S7f2 done** — `std.math`, its text byte for byte what Lyric 5 prints, generic over the tower at
  the cost of a call over `float`. Found: the release binary did not run (P31).
- **S7f3 done** — `From` and `Into`, `Into` a block whose target only its conformance names (05
  §13 rule 9), asked where an instance is wanted. A block on one instance holds several members of
  a name (P22). Found: three Lyric 5 bugs (lyric#670, #671, #672) and a silently wrong conversion
  through a shared generic, fixed and pinned.
- **S7f4 done** — `BigInt`, a Lyric 5 module behind 17 natives, the first natives to charge the
  budget before they work. Found: an own `equals` did not answer for a struct's fields, and a type's
  constant read the importer's names (silently wrong), both fixed and pinned. P32–P34.
- **S7f5 done** — `Bytes`, `b"…"`, `toBytes()`, `string.fromUtf8`, 17 natives that charge by their
  bytes; a loop over them costs about 1.45 times a list's. `fs.readBytes`/`writeBytes` come with S7g.
  Found: the VM's objects behind a readable field reached an ICE from a script, now `LYS-RT0007`.
- **S7f6 done, S7f done** — `std.random` gives Lyric 5's stream for a seed and asks for no right;
  `std.random.system` draws from the system with `os` (P35). Found: `import std.random` cost 204 ms cold,
  since `nextFloat` holds `Float` and so loaded the number tower; names are whole now, about 80 ms.
- **S7g1 done** — `std.io` over memory, in Script; `IoError` in the prelude; `bytes.copy`, `bytes.find`. Found:
  the field `this.taken` holds `.take`, which loaded `std.iter` and cost 200 ms; every such check is by whole names now.
- **S7g2 done** — the console over `call.w`, the general way a native waits, charged before it starts; `readLine`
  throws `[IoError, Cancelled]`. Found: a report stood before the output still buffered; `finish` flushes first.
- **S7g3 done** — `std.path` in Script, no right, differential against Lyric 5 clean on both systems' forms. Found:
  `path.join` in a script loaded `std.iter`, +340 ms cold; a module's name is a receiver now where the word is nothing else.
- **S7g4 done** — `std.fs`: `File`, `OpenOptions` and the conveniences over `call.w`; a cancel does not end a file's
  call. Found: a value block that does not come out was refused where Lyric 5 takes it; it is `never` now.
  `import std.fs` costs +197 ms cold (Debug), it loads `std.io`.
- **S7g5 done** — `std.fs`: directories, metadata, `walk`, `copy`, temporary places (format 41). A call on a generic's
  type parameter now throws what its argument's member throws, resolved per call: `s.startsWith("a")` under a written
  `throws` was refused (§6 rule 5). The Windows failure of S7g4 was a test's: a path unescaped in assembler text.
  `import std.fs` cold 521 → 694 ms. 774 cases, 368 tests; see 14.
- **S7g6 done** — `fs.glob`, whose API is mine since Lyric 5 has none (§12 rule 24; P39 asks for a look). 783 cases,
  368 tests. With it **S7g is done**, see 14.
- **S7h1 done** — `args` and `exit` in the prelude, what follows the file is the script's, `--` for a package's
  program (format 42). S7h is cut in six: `args`/`exit`, the rest of `std.os`, `os.signals`, `std.process`, `std.time`
  without zones, zones and patterns. 794 cases, 370 tests; see 14.
- **S7h2 done** — the rest of `std.os` (format 43). `os.envs()` answers pairs, not Lyric 5's `Map`: the word `Map`
  loaded the collections for every `import std.os`, +170 ms cold (P40). A `std` module hiding a prelude name no
  longer warns: `os.exit` made every program with `import std.os` uncacheable. 807 cases, 371 tests; see 14.
- **S7h3 done** — `std.process` (format 44) and `os.Signal`. A `std` module's import of a module with a right asks
  for none; the user's import does. The conformance runner hands the cases the binary under test, so a case's child
  is a script. A read a cancel ended may take the next bytes (P41). `import std.process` costs +187 ms cold,
  +110 of it a compiler cost that already held (P42). 821 cases, 373 tests; see 14.
- **S7h4 done** — `os.signals()` (format 45): Lyric 5's subscription behind a script channel of sixteen. Closing
  it ends the subscription at once; the run's end ends those left open, and while one is open a run whose tasks
  all wait waits for a signal. 824 cases, 374 tests; see 14.
- **S7h5a done** — the base of `std.time` (format 46): `Duration`'s arithmetic, order, Go text and `parse` by
  `extend` in `std.time`, `Instant` in its own small module (`std.fs`'s `Metadata.modified` loads no calendar),
  `Monotonic` on the run's clock. `import std.time` +58 ms cold. 832 cases, 374 tests; see 14.
- **S7h5b done** — the calendar of `std.time` in Script (format 46): `Date`, `Time`, `Weekday`, `TimeError`,
  fixed zones, `DateTime` at its offset, strict RFC 3339, `Instant`'s text and `parse`. `import std.time` +103 ms
  cold over S7h5a, linear in its source (P21). 838 cases, 374 tests; see 14.
- **S7h6a done** — the zones of rules (format 47): `Zone.load`, `fromTzif`, `fromPosix`, `local` over Lyric 5's
  rules, the resolution of a local time in Script, `ZoneInfo`, `DateTime.zone`, `plusDays`, `withZone`,
  `zoneInfo`. `import std.time` +114 to +141 ms cold over S7h5b, more than its length (P21). 842 cases, 374 tests;
  see 14.
- **S7h6b done** — the patterns of `std.time` (UTS #35) in Script: `format`, `parseWith`; Script reads back
  `ZZZZ`, `ZZZZZ` at UTC and a year's sign, which Lyric 5 refuses (lyric#690). `import std.time` +416 ms cold
  over S7h6a, linear in its lines (about 1 ms a line in the debug build, P21). 844 cases, 374 tests; see 14.
- **S7i1 done** — `std.test`'s assertions in Script (12 rule 33): `assertEq` and its eleven siblings, `fail`;
  `got 2, expected 3`, the first difference of long values below. `@callerExpr` waits for attributes (P43), a
  string's `Contains<char>` for S11 (P44); `assertPanics`, subtests and the runner come with `lyric-script test`.
  20 mutants, all killed as predicted; 847 cases.
- **S7i2 done** — `std.csv` in Script (12 rule 34): `parse` and `format` after RFC 4180, `CsvError` with line
  and column, `CsvOptions` for the separator and LF. 23 mutants, all killed as predicted; 851 cases.
- **S7i3 done** — a module's `let` and `var` take a visibility word as a declaration does (04 rule 5, 02 D2;
  S7i3a), and `m.x` asks it; `std.log` in Script (12 rule 35). 15 mutants, all killed as predicted; 855 cases.
- **S7i4 done** — `std.cli` in Script (12 rule 36): `Cli` declares flags, options, arguments and commands,
  `parse(args)` reads them, writes the help and the errors itself (exit 0 and 2), `tryParse` throws `CliError`.
  28 mutants, all killed; 863 cases. **S7i done.**
- **S7j done** — the VM's call path: its own frame stack instead of `List<CallFrame>`, `match` instead of `==`
  on `Op` in the hot path, no fuel write without a limit, no `inject` write per instruction. Release build,
  instructions (cachegrind): `fib` −13 %, `loop` −9 %, `objects` −9 %, `fibsrc` −14 %, `sortby` −17 %; the
  prediction for `fib` (−20 to −30 %) missed: dispatch, outside the cut, is ~60 instructions per VM op. 11
  mutants as predicted (one equivalent survives); 863 cases, 376 tests.
- **S7k1 done** — measurement point 3 (`bench/README.md`): eight programs in Script source and as 4.x
  programs, release build, warm cache filled by the debug build (P46). Run 1 missed the ratchet (4.77×): the
  compiler lowered `while` badly. S7k1b: a statement assignment writes nowhere, `add.imm` for small literals,
  a comparison in a condition jumps itself (through `jump.lt.i` alone — a `jump.le.i` moved the dispatch
  loop's allocation, P47), a literal condition jumps always or never. **Runs 3 and 4: 5.18× and 5.13×, the
  ratchet holds**; VM programs alone 4.31×/4.34×. 4 mutants, all killed; 381 tests.
- **S7k3 done** — P45: a write through a module's name refused with its own words, as Lyric 5 refuses it
  (lyriclang/lyric#705); 865 cases.
- **S7k2 done** — P21, cold start on the release build: `hello` 35.5 ms cold, 4.6 warm — **both ratchets hold**
  (≤ 50 / ≤ 10 ms). A fifth of a cold start was writing the cache: `opNumber` built `Op.all()` per instruction;
  read from the variants at compile time now (S7k2b), `hello` 36.2 → 30.1 ms, `rename` 94 → 76 ms. The release
  build does not compile `topwords` (P48, lyric#667). The two target programs of 02 are examples in CI
  (`examples/targets`). 382 tests. **S7k done.**
- **S7 closed** — design 12's lines against the code (14, "S7, Abschluss"); the target programs in CI.
- **SCa, SCb done** (2026-12-10) — a list, a range, a set and a deque have the iterator's adapters
  and terminators and answer a list (`(0..n).map(f)` no longer `LYS-SEM0012`); `sortedByKey` on iterators
  and collections, `string.words()`; `examples/targets/topwords.lyrs` is design 15 C7's text. One block
  serves the five collections: they conform to an internal `__Collection` (an iterator never does), since
  a block over every `Iterable` would reach the iterators too. A list keeps its own `dedup()` (in place)
  and `join`. 383 tests; 8 conformance cases, on the spec's branch `sc/script-character` — `spec.pin`
  names its commit until it is merged into `script`.
- **SCe done** (2026-12-14) — `std.json`: the `Json` enum with the literal protocols, `parse` with
  line and column, `format`, `j[key]`/`j[index]`, the accessors. Written in Script, not an adapter over
  Lyric 5's (plan 14 said adapter): no native, and the budget counts it as any script. 384 tests, 9 cases.
  CI is green on the four targets with the release archive of Lyric 5.0.1 (2026-12-14).
- **SCc, SCd1 done** (2026-12-14) — `"""`: the reader already took the closing line's blanks off
  (LEX0014, LEX0015 existed); now `r"""` keeps every character, LEX0015 points at the offending line, and a
  line of too few blanks is refused. `std.regex`: `Regex.parse`, `captures`, `Regex :: Pattern` over Lyric 5's
  Pike VM (RE2 syntax, linear), four natives that charge `1 + n/32` before they look. The literal `re"…"`
  (SCd2) is open. 388 tests; 6 and 10 cases.
- **SCd2, SCg done** (2026-12-15) — `re"…"`: a token of its own, checked when the script is compiled
  (`LYS-LEX0902` at the place within the literal), a call of `std.regex`'s private helper, the module
  loaded where a text holds the literal; a run keeps the compiled patterns by their text (64 at most);
  a `Regex` prints as its literal. Rights: the class `clock` for `std.time` and `std.random.system`, held
  by a run from the command line; `trust.toml` with a table per path, the answers `j`/`i`/`N`, the verb
  `trust` (`--list`, `--revoke`); the decision is a pure function (`rights.decide`). **Not seen at a real
  terminal:** the question and its three answers — tested through `decide` and `answerOf`. Bytecode
  format 48: a cached module carried `os` for the clock. 404 tests; 913 cases.
- **SCf done** (2026-12-15) — the command literal: a token, words with quotes and holes, the shell
  characters refused with a hint; the checker types the holes and tells a statement from a value by the
  place; the module asks for `process` at its first literal's line; it runs through `Command`, which now
  finds a program through `PATH` and `PATHEXT` on Windows and runs a `.cmd` or `.bat` through `cmd.exe`
  with the line in a variable of the environment (P55). `ProcessError`. 415 tests; 927 cases.
- **SCh done** (2026-12-15) — `main`'s signature is the command line: `///` lines stay at a function,
  the checker writes the signature down and a first call, `<command-line>`, reads the arguments through
  `std.cli` (typed values, choices, `--no-`, the rest added there) — help and a misfit end before a right
  is asked for and before a statement runs; then the rights, the statements, `main`. `LYS-SEM0906` is
  retired. The three target programs of 15 C7 stand in `examples/targets` in the design's text and run in
  CI. 423 tests; 979 cases.
- **SCi done** (2026-12-15) — one-liners: `-e`, `-n`, `-p`, `--begin`, `--end`, `-F`, `-`. The texts
  are assembled into one entry (`src/oneliner.lyr`, a pure function) and compiled as a script is; a finding
  is shown in the option's own text. In these texts a module of the standard library answers to its last
  name and the last expression's value is written. Own text holds the rights it asks for; a script from
  standard input only what the run gives. `-e '1 + 1'` takes 478 ms cold and 44 ms warm on the debug
  build. 439 tests; 990 cases. CI: macOS arm64 found no runner twice (2026-12-14, -15), the other three
  targets green.
- **SCj done** (2026-12-15) — the repo's own scripts are Lyric-Script: `bench/derive`, `oracle`, `run`,
  `suite`, `startup/run`, `prepare`, `prepare_suite` (640 lines of Python and shell, now 950 with two shared
  modules); the old ones are gone. `derive` gives the committed `derived.txt` again; `run`, `suite` and
  `prepare` were compared against stand-ins for `lyrvm` and `lyrc` on Windows, not on a real measurement
  (no Linux at hand). What was missing or awkward: P58–P66. `oracle` takes 47 s on the debug build where
  Python takes 1.3 s — the release build is the number that counts, and it does not compile a script
  (P58). P53 (the checker's overflow) and P56 (the initializer's message) are fixed. 441 tests; 992 cases.
- **SC0a done** (2026-12-15) — `:: I & J` at every place after `::`; a list, `:: [I, J]` or `:: I, J`, is
  `LYS-PAR0066` with the hint; `:: [I]` stays. 81 places in `std/`, 33 in 24 conformance cases rewritten.
  Found on the way: `<T :: From<string>>` did not parse (the `>>`), fixed. 447 tests; 999 cases.
- **SC0b done** (2026-12-15) — the library's names are Lyric 5.0's: `s.bytes()`, `s.findAll(p)`, `firstWhere(p)`
  the value and `find(p)` the index, `Bytes.find(x)`, the checked, saturating, wrapping arithmetic and the bits
  free in `std.math`, `pow` over `Pow`, free `clamp`; a list's `indexOf(x)` stays. An old name is refused with
  the new one as help. The natives `__int_bits` and `__int_rotate` are unused now, and `BigInt` is no `Pow` yet
  (both SC0e). 448 tests; 1011 cases.
- **SC0c done** (2026-12-17) — `?T` where a `?U` is taken; `if (let P = e) a else b` as an expression; `++` and
  `--` on an `int` alone; `x[^n]` on every `Index<int>` that is a `Length`, the prelude's new interface (list,
  `Deque`, `Bytes`); `1__0` and `1_` refused (`LYS-LEX0005`); a jump out of a `defer` is `LYS-SEM0236`.
- **SCk2a done** (2026-12-17) — `round(x, digits)`, `median`, `geomean`, `percentile`, `json.of(v)`,
  `Output.text()`, `fs.tempDir(prefix)`, a repeated option of `std.cli` (`Args.all`); `bench/` uses them. The
  option of `main` and `json.of` of a map wait for SCk2b. Bytecode format 50. The cold start of one `println`
  stays (median 727 ms after, 746 before, debug build). 453 tests; 1041 cases.
- **SCk2b done** (2026-12-17) — a list parameter of `main` that is not the rest is an option given several times
  (`--tag a --tag b`; `LYS-SEM0912` retired); `m[k] = []` takes its type from the map; a reserved word as a
  name, `(A) => R` as a type and `f(x, name = v)` say what is meant; `json.of` of a `Map<string, T>`.
- **SC0d done** (2026-12-17) — `import std { io { println }, fs as f, math.abs }`, an `import` in a block that
  holds for it and asks its right as one at the top, `self.` for the package's own name. The `extend` blocks of a
  module still reach the whole program (SC0e). 476 tests; 1085 cases.
- **SC0e done** (2026-12-17) — the rest of Lyric 5.0: every instance method is a value through its object, an
  interface's and a generic type's too (`s.area` on an interface value ran a wrong function before); `I.m(this)`
  in a type's own implementation is the interface's default (it called itself without end); `LYS-SEM0089` for
  every form of a shared name, `util.f` a value; `_` several times among the parameters; a local and an import of
  one name in one block refused. `assertPanics`, `Instant.ofEpochMillis`, seven members of `string`, `BigInt` a
  `Pow`; `leadingZeros` and `popCount` back on the VM's native. The reach of `extend` blocks is its own slice,
  SC0g. 487 tests; 1116 cases.
- **SC0g done** (2026-12-17) — the methods of an `extend` block without a conformance are there where its module
  is imported, directly, through a `pub import` or for a block; elsewhere the message names the module. Two
  modules' methods of one name are refused at the call both reach (`LYS-SEM0235`). A block's constants still hold
  in the whole program. `Json`'s and `Output`'s members stand in their types. 493 tests; 1122 cases. Under load a
  case ran into the suite's 60 s twice (two cases, 0.6 s each alone); 120 cached and 240 uncached runs, four at a
  time, did not repeat it.
- **SC0f done** (2026-12-17) — every chapter compared with Lyric 5.0 hunk by hunk, its base the tag `v5.0.0`; 23
  cases more (1153, all pass). What was found and decided is SC0h; what later milestones build is P67. The
  release measurement waits for lyric#667.
- **SCk, first part** (2026-12-17) — `5.abs()`, `2.0.sqrt()`, `5.min(3)` name std.math's function; a fault inside
  a statement's own braces leaves no second diagnostic; the cache key holds the size and time of the toolchain's
  file. Design 15 checked sentence by sentence against the build. The question for rights was answered in all its
  ways in a pseudo-console. Cold and warm start, debug build, median of 5: topwords 1719 and 266 ms, rename 1845
  and 462, grep 1884 and 302, `println("hi")` 450 and 45. 496 tests; 1161 cases.
- **SC0h done** (2026-12-17) — aliases with type parameters, `type Pair<T> = (T, T)`, and a type's members
  reached through its alias; a trailing block takes a tuple apart, `{ (k, v) => … }`; every form of Lyric 5 that
  Script has not is refused once with what to write (`LYS-PAR0920`); a bound written twice (`LYS-SEM0078`); the
  arguments choose among two instances of one interface in the bounds; a generic method is no value
  (`LYS-SEM0060`); an assignment as a condition is warned (`LYS-SEM0202`); the constraints of a type's own
  parameters are checked at its uses, which nothing did before (`LYS-SEM0028`); the deadlock panic names the
  waiting call; `-h` after a verb. The review found two regressions no case held — `T :: A & B` with a member of
  one name, a block whose value is a lambda — and two ways into LYS-ICE0001 through an alias; each is a case or
  a unit test now. 521 tests; 1208 cases.
- **SC is complete** (2026-12-17) — SCk closed it: the CHANGELOG is written, the release measurement waits for
  lyric#667. Cold start of `println("hi")`, debug build: 0.41 s, as before SC0h (31 runs of each build in turn).
- **Lyric 5.0.2** (2026-12-14): the newest stable release; `lyric.toml` and `lyric5.pin` name it, nothing
  to port from 5.0.1.
- **Toolchain until 1.0** (decided 2026-12-27, design 14): **Lyric 5.1.1**, in the tree since S10k; 5.2 comes in a 1.x. What SIMD and raw
  components (Lyric 5.3) give the compiler and the VM is an analysis for 5.3 or after 1.0.
- Next: **S15**, the release: the CI on every target, a dry run of the archives, then `v1.0.0`; the bounds on time are measured (P79). S10 was the rest of `std`; S9 was hot reload; SC was the script character (plan 14, "SC — Slices": SC0 the base on Lyric 5.0, SCa adapters at the collections, SCb
  `sortedByKey`/`words()`/`topwords`, SCc triple-quoted strings, SCd regex, SCe `json`, SCf the command
  literal, SCg rights at a terminal, SCh `main` as the command line, SCi one-liners, SCj the repo's own
  scripts, SCk the close). Exit criterion: `topwords`, `rename` and `grep` run in CI in the text of 15 C7; no
  script in `bench/` is Python or Bash; a trusted script runs in a pipe without `--allow`.
- **S8 done** (2026-12-17; 14, "S8 — Slices", planned 2026-11-12, built by 2026-11-24, merged after SC; lyric-script#10, lyric-spec#441):
  - **S8a done** — the instance (`init`, `call`, a panic leaves it ready), a host's `Vm` (`load`, `compile`, `loadTrusted`, findings as values), values at the boundary (format 48, `Callable`, `Value`, `CallResult`).
  - **S8b done** — `resume` with grants that add up (P34), deadlines in slices, `abort` with a register of what the script opened, natives that pay for their work (P33); 416 tests.
  - **S8c done** — the allocation budget: the runtime's counter, `Halt`, `setHeapLimit`; 420 tests.
  - **S8d done** — `inst.start` and `inst.step` for a host that never blocks; 425 tests.
  - **S8e done** — scopes on `file` and `net` grants; every file native checks its resolved paths (links followed); 431 tests, 870 cases.
  - **S8f1 done** — attributes of kind 2: `@Name(args)` before a declaration, the closed list checked (`SEM0011`, `0065`, `0066`, `0068`, `PAR0042`); 875 cases.
  - **S8f2 done** — the host's modules: `vm.host(name, source)`, `import host.<name>`, `@Requires("right")` asked at load like `std`, `vm.implement`, a `HostFailure` is a panic (`LYS-RT0900`); the call goes through `call.n` with a stub, `runTask` untouched; format 49; 441 tests, 876 cases.
  - **S8f3a done** — the host's handles: a class without fields in a module of the host, a number of the host's at the boundary (`Value.Handle`, format 50), `LYS-SEM0932` for one the script builds; attributes stand before methods now (09 At, missed in S8f1); Lyric 5 bug lyric#740 worked around; 449 tests, 878 cases.
  - **S8f3b done** — the host's structs cross as copies (`Value.Struct`, format 51); errors of the host are structs `:: [Error]` its functions name in `throws` (P14), thrown in the script; an undeclared one is a panic; 454 tests.
  - **S8f3c done** — callbacks: a function type at a parameter of the host's function (`Boundary.Fn`, `Value.Callback`, format 52); the implementation gets its `Caller` first and calls a callback to its end within the call's budget — a wait, the budget's end or `exit` in it is `LYS-RT0901`, nesting stops at 64 (`LYS-RT0006`); callbacks are lent, `caller.keep` keeps them for `inst.invoke`, `inst.release` lets go; phase `Running`; Lyric 5 bug lyric#744 worked around; 464 tests.
  - **S8g1 done** — a seed at `load`/`loadTrusted` fixes the instance's hashes (zero key, seed first); `owner` gone, ownership follows from the API's types (spec 13 rule 9); P70 (`sleep` without a right) opened; 467 tests.
  - **S8g2 done** — `Map<K, V>` with a key of `int`, `char`, `bool` or `string` and a value that crosses goes over the boundary as a copy in its order; the host's map is built with the script's hashes under the instance's seed, a key twice is misuse; format 53; 472 tests.
  - **S8g3 done** — an instance takes one entry of the host's at a time from any thread (an atomic per instance), `inst.resting()` says when it may move, the Vm is sealed by its first load/compile, the cache's part file is unique per thread; 478 tests.
  - **S8h1 done** — the C ABI's core: `liblyric_script` with 36 exports over numbered handles (VM, instance, values, results), every export a status, a C test (62 checks) in the CI on all four targets; `version` moved to `lyric_script.toolchain`.
  - **S8h2 done** — functions of the host's in C (`lyrs_vm_implement` with a function pointer over numbers), fail/throw/invoke/keep through the call's number, callbacks kept and invoked, handles, compile and loadTrusted, the heap limit; 49 exports, the C test at 99 checks on Linux and Windows.
  - **S8i done** — `@ScriptApi("name")` on a struct of static methods makes the `.lyrs` file and the registration; the example host `examples/hosts/lyric5` runs it in the CI against its pinned output (`lyric5 test` expands no macro, lyric#745); 482 tests. The C test on Windows goes through the DLL (lyric#746).
  - **S8 close** — the example hosts in C and Lyric 5 run in the CI against their pinned output; **Messpunkt 4 holds** after a fix it found: every instance carried its own module (807 KiB), now a VM shares its code (01 S9, 11 Thr) — an empty instance 17.7 KiB, the first instance from bytecode in a fresh process 1.55 ms in release (`bench/README.md`); P70 decided; P71 opened; lyric#745–747 filed; 484 tests.
  - **Pin `87284914`** (2026-11-24) — the CI's native `lyric5` at `c2e88a96` expanded no macro (`ICE0001` in the `@ScriptApi` doc-test; locally the JIT build hid it, and the local script did not read `test`'s exit code), fixed in lyric#735. The move brings M17's library and syntax: `:: I & J`, `bytes()`, an integer's arithmetic from `std.math`, a `Format` value formats itself (the `fstring…` helpers are internal), the prelude's `text`; `fmt` breaks chains before each dot and drops one comment (lyric#749, moved). The merge onto main uses the release instead (5.0.2, `lyric5.pin`); the workarounds for lyric#740 and #744–#747 stay.
  - **Merge of S8 into main** (2026-12-17) — S8 and the script character (SC) meet: bytecode format **54** (both sides were at 53 with different natives: SC's four regex natives are 156–159, S8's `Host` is 160); S8's `LYS-SEM0907`–`0909` are `LYS-SEM0930`–`0932` (main's command-literal codes keep theirs), 12 rule 37 is rule 42, 17 rules 2–5 are 3–6, P49–P51 are P69–P71; a scope on `file` leaves a run's own lookup of a program's file (`.cmd` on Windows) unfenced, a run holds `clock` from the command line only and an embedded instance where the host gives it. Found at the review and fixed: a format's width and precision cost nothing (12 rule 42); `remove`, `removeDir` and `rename` reached a link outside the scopes that leads into them, and a write through a link that leads nowhere left them (17 rule 6); a cancelled command literal left its child running (P54). The case of the dangling link runs on POSIX only. 646 tests, 1227 cases.
- **S9 done** (2026-12-21; 14, "S9 — Slices", planned 2026-12-18):
  - **S9a done** — the module carries its state table (format 55, now 56): `Module.state` (each top-level `let`/`var` of the script's own modules, closures included, a top-level `fn` is no binding; `sig` as canonical type text from `typed.sigOf`, with its global slots) and `Module.shapes` (one per descriptor an object of the script's own types can carry: each struct and class, each variant of an enum with payloads, and each *instance* of a generic under its sig, `Pair<int, string>` — the bare generic has none —, with fields, placed slots and `variants`); `check` tests ranges, types, and that no two shapes share a name or a descriptor; the disassembly prints both as comments; 664 tests (18 new).
  - **S9b done** — `TypeShape.kind` (`struct`, `class`, `enum`, `variant`; read, written, printed, checked) and `src/vm/reload.lyr`: the pure `planReload(old, new)` gives each binding `Carried`/`Recomputed`/`Reset`/`Dropped` (with `reaches`, the changed types its value can hold, a lower bound) and each type `Same`/`Rebuilt`/`Gone`/`New` with its field and variant plans (a changed kind is one `Gone` and one `New`), `mentions` reads a type text, `reportOf`/`reportText` give the report as a value and as text; nothing exported yet; 36 new tests (35 in `tests/reload.lyr`, 1 in `tests/statetable.lyr`).
  - **S9c done** — `Instance.reload` (also `Vm.reload`) swaps in a new module: `GlobalDecl.decl` numbers the declaration so its names are carried together or not at all, a new op `jump.carried` skips a carried `var`'s initializer (format 56), the script's tasks are cancelled and drained on the old code, the heap of each carried binding is walked and its objects re-pointed to the new module's types, callbacks the host kept answer `Stale`; conservative: a binding holding a closure, coroutine, unfinished task, an object of a type that is not `Same` (or whose type reaches one, because a field-less enum's tag has no descriptor for the walk to meet) or a binding whose type reaches a changed type is reset (no rebuild until S9d); 739 tests (39 new: 32 in `tests/reloading.lyr`).
  - **S9d done** — the default of each field of a type of the script's own modules is a hidden function `<default Type.field>` (`FieldDecl.init`, format 57; constructors untouched), `carryOf` in `reload.lyr` decides which changed types can be carried (a struct, class or variant whose fields are all kept or have a default that touches no global — scanned through the calls — a field-less enum whose old variants are a prefix, a payload variant by its name with its tag set anew), and `Instance.reload` rebuilds the objects of such types in place under one budget for the whole reload (same object, new `scalars`/`refs`/descriptor), staging every object first with the defaults run on the new module, so a failing default leaves the old version standing (`Reloaded.applied` false); 797 tests (58 new: 34 in `tests/reloading.lyr`, 20 in `tests/reload.lyr`, 4 in `tests/statetable.lyr`).
  - **S9e done** — `@Migrate fn score(old: int): float` joins the closed list of attributes (`LYS-SEM0933`–`0937`: placement, form, a `var` of its name declared alone, its type, one hook per `var`); the hook is a hidden function `<migrate score>` that is no name of the script (it clashes with nothing, is not exported), `Module.migrates` carries its binding, function and parameter type (format 58, `# migrate` lines in the disassembly, checked), `planReload` makes a `var` whose type changed `Migrated` where the hook takes the old type (`ReloadReport.migrated`, a line `migrated: a, b`), `Instance.reload` refuses a hook of another type or one that reaches a top-level binding (`MigrateError`, before anything is touched), and otherwise runs the hooks once each on the new module after the rebuild and before the swap, on the one budget — where one fails the objects get back their slots and descriptors and the old version stands without its tasks (what a hook changed in an object it was given stays, in a rebuilt one it is lost); 836 tests (39 new: 18 in `tests/reloading.lyr`, 8 in `tests/reload.lyr`, 8 in `tests/checker.lyr`, 4 in `tests/statetable.lyr`, 1 in `tests/asm.lyr`).
  - **S9f1 done** — `run --reload FILE` (repeatable) loads each file in order as the new source of the entry once the top level has ended, and says one report each (`reload FILE: applied` or `not applied`, then the lines of `reportText`; with `--json` one `reload` object on standard output), a source that does not compile or whose rights the start's rules refuse leaves the old version and the exit code at 1, a `@Migrate` hook that does not fit is `LYS-CLI0013`; `run --watch` keeps the process open, runs the top level in slices, polls the entry and the script's own modules (size and time, then content; a change must stay the same for one poll) and reloads a ready instance, or aborts a running one — which leaves it `Ended` — and starts a fresh one (`restart FILE`), with `Instance.idle` stepping the tasks a finished top level left; `lyrs_instance_reload` with `lyrs_reload_applied`/`report`/`abandoned`/`result` (the ABI version stays 1: new exports are compatible); `LYS-CLI0013`–`0015`; 875 tests (39 new: 24 in `tests/livereload.lyr`, 15 in `tests/clireload.lyr` running the built binary), the C test 156 checks.
  - **S9 close** — the example hosts in C and Lyric 5 reload a mod (a counter in a `var`, a class that gains a field, a source that does not compile, a `@Migrate` that changes the counter's type, a callback kept before the reload that is stale after it) and run in the CI against their pinned output; the C test and the hosts run on Windows locally. Two faults of the CLI's reload output are fixed: every message of the reload and watch paths now comes after what the program printed before it (standard error flushes standard output first, in one function), and with `--json` every message is one NDJSON object on standard output — a version not applied says `"applied":false` and a `"reason"`, a file not loaded adds `"loaded":false`; the `reload` object of an applied reload is unchanged; 7 new tests in `tests/clireload.lyr` (22 there); 882 tests, the C test 156 checks. The spec (`spec.pin` 442221b, branch `sc/script-character`): chapters 17 (rules 7–14), 14 (rules 8, 9), 13 (rule 12) and 11, 59 conformance cases of reload (1286 in all, 1284 run on Windows), the runner's `run-option:` and `in-case-dir`.
- **S10** (14, "S10 — Slices"), closed 2026-12-28 with the spec at `32906fd`: **S10a done** — `std.encoding` (`Base64` and `Base64Url`, padded and not, `Hex`, `Utf16`, `EncodingError`), `std.hash` (`crc32`, `crc32c`, `adler32`, `Fnv1a64`, `FixedHasher`, `hex64`; Lyric 5's seeded `DefaultHasher` is left out) and `std.uri` (`Uri`, `Query`, `Percent`, `Component`, `removeDotSegments`, errors as `ParseError`): Script over sixteen natives that are adapters to Lyric 5's modules, appended after `Host` so no number moves, each charging by the length of its input; 900 tests (18 new, `tests/purestd.lyr`); spec 12 rules 43–45 and 15 conformance cases (1301 in all). **S10b done** — `std.compress` (`Gzip`, `Zlib`, `Deflate` over `Bytes`; a writer of each over any `Writer`; a reader of each over any `Reader`, which reads its source whole at the first `read`), `std.crypto` (`Digest`, `Sha256`, `Sha512`, `Sha1`, `Md5`, `Hmac`, `sha256`, `constantTimeEq`) and `std.crypto.system` (`randomBytes`, `randomInt`; right `clock`): Script over fourteen more natives (`src/vm/packing.lyr`). Decompression works in steps of at most 64 KiB, each charged before it starts; compression charges by level for the worst input found (32 bytes: 4 units at level 0, 128 at 6, 2048 at 9). Two faults found: **Lyric 5's `DeflateWriter` (5.0.2 and 5.1.1) writes wrong data** where a block fills by itself (incompressible input past some 32 KB, silently for raw DEFLATE) — worked around by a sync flush every 16383 bytes, to be reported upstream; and **Script's compiler does nothing for a generic method called through an interface bound** (`fn update<T :: [I]>(x: T)` of an interface, called on a `D :: [Digest]`) — `Digest.update` takes the interface type `HashInput` instead; the fault is open. 922 tests (22 new, `tests/compresscrypto.lyr`); spec 12 rules 46–48 and 14 conformance cases (1315 in all). **S10c done** — `std.toml` (the `Toml` enum with `Null`, `TomlDatetime`, `parse`, `format`, `of`, `TomlError`, `TomlFormatError`; no right), written in Script with no native, as `std.json` is: **Lyric 5's `std.toml` (5.1.1) was not fit to build on** — it extends inline tables, defines a table twice where a quoted key holds a dot, takes DEL and an offset minute of 99, and reads 40,000 keys in 29 s (to be reported upstream); 957 tests with those of P72 (23 new, `tests/toml.lyr`); spec 12 rule 49 and 9 conformance cases (1333 in all with P72's); compared with Python's `tomllib` on 12,000 generated documents. Not there: `path`; `decode` and `encode` came with S10e. **S10d1 done** — data attributes: a struct with a target marker of `std.reflect` (`OnFunction`, `OnType`, `OnInterface`, `OnField`, `OnVariant`, `OnAny`) stands before a declaration, a field or a variant, as `@Route { path = "/x" }`, `@Route("/x")` or `@Route`; its arguments are constants, top-level `let`s among them (P69), at most 10000 parts of them; checked and kept per declaration (`Program.attributes`), read by nothing until S10d2; `LYS-SEM0067` and `0094` are new; 22 tests, spec 11 rules 2–7 and 15 cases. Fixed beside it: a script's first statement being `using let` or `defer` did not see the script's imports. **S10f done** — `std.net` (`IpAddr`, `SocketAddr`, `TcpListener`, `TcpStream`, `UdpSocket`, `Shutdown`, `resolve`; right `net`) over fourteen natives (`src/vm/net.lyr`), and the scopes of `net`, `HOST` or `HOST:PORT`, checked at the address for `connect`, `bind` and `sendTo`; 30 tests on the loopback, spec 12 rule 50, 17 rule 6, 14 cases. **Seen on Windows only.** **S10g done** — `std.net.http`, an HTTP/1.1 client and server in Script over `std.net` (`get`, `post`, `Client`, `Server`, `Request`, `Response`, `Headers`, `Body`), no native: one reading of a message's framing, bounds on heads and bodies, timeouts, redirects without credentials to another origin, a handler's error text kept from the client; no `https` (P73); 21 tests, spec 12 rule 51, 13 cases, compared with Python and `curl` on the loopback. Fixed beside it: a struct's text was as deep as its fields, and nine of them overflowed the stack of a host's task. **S10d2 done** — `std.reflect` reads a program's own types: `typeOf(x)`, `TypeInfo.of<T>()`, `reflect.fields(x)`, with name, module, kind, arguments, fields and `get`, variants, conformances and attributes, seen from the module that asks; kept as data in a section of the bytecode (`bytecodeFormat` 59, natives 205–219), written only for a program that asks; 7 tests, spec 11 rules 8–15, 14 cases. Fixed beside it: printing a tuple behind an interface ended the VM with an internal error. **S10i done** — no script's text ends the process that compiles it: parsing, checking and lowering run on a task with a stack of its own, for the command line, a host's `load`, a reload and `-e`; nesting is refused past 128 levels (types, patterns and import lists counted too), a chain (`a + b + …`, `a.b().c()…`, `??`, `else if`, `T[][]`) past 2000 links, each `LYS-PAR0045` at its place, and what overflows even that stack gets the same code. A deadlock's report shows the failed tasks nobody awaited, three at most. Spec 02 D6 and 10 rule 3, five cases. Compile time unchanged. **S10d3 done** — `e.name()` on every enum, `E.variants()` and `E.fromName(s)` on one whose variants hold nothing; `reflect.module()` and `reflect.module("a.b")` with `functions()`, each with name, parameters, type, attributes and `value<F>()`, the function as a value of the written type; a `TypeInfo` is `Hashable`; `attributes()` after a reload answers from the running version. Fixed first: a type built of a type parameter (`T[]`, `?T`, `(T, int)`) is itself in the copy that gets it, so `y is T[]` holds for a struct too. `bytecodeFormat` 60, natives 220–223, `LYS-SEM0940`; spec 03 rule 12, 11 rules 15–21, twelve cases. **S10h done** — `std.term`: `isTerminal`, `size`, `colorsEnabled`, styles and the sequences of the cursor and the screen, `TermDecoder` (keys, mouse, paste, from bytes cut anywhere, linear, no input ends it) and `TermSession` in raw mode with `readEvent(timeout)` and `events()`. No right: a host gives its terminal with the option `terminal` of `load`, the command line always. Every end of a run restores the terminal, and a halt for the budget does until `resume`. The decoder is Script, since Lyric 5's panics on a number of twenty digits; raw mode and the bytes go through the runtime's symbols (`src/vm/term.lyr`), which the port to Lyric 5.2 has to look at. Natives 224–231; 12 tests, spec 12 rule 52, 13 rule 2, ten cases; keys, mouse, paste, resize and every end checked by hand in a Windows pseudo console. **Not seen on Linux or macOS**; the C ABI has no such option (P75). **S10e done** — `std.codec`: `:: Codable`, `:: Encode` or `:: Decode` in a type's list writes its codec (structs, classes with their parents, enums, generic ones), known without an import and loaded only where used; `@Codec` renames, leaves out, tags; a field the data lacks takes its default. `json.decode<T>`, `json.encode`, `json.toJson`, the same three for `toml`, where a time is a date-time and a `null` field is left out; `Encoder` and `Decoder` are interface values, so a type has one copy for every format. Nesting ends at 256, for a value that holds itself too. The program "data" of 15 C7 runs in the CI against a server in Script on the same machine. Fixed on the way: a static member of a generic instance gets a copy of its own; data attributes on generic declarations, `LYS-SEM0067` is gone; `include` in `lyric.toml`, without which the package did not build as a git dependency. Spec 12 rules 53 and 54, 11 rule 5. **Not measured:** the 2 % bound on the cold start on a quiet machine, TOML's speed. **S10j done** — building blocks for a host in Lyric 5: a call of the host's costs under 2 µs (6.5 before); `spent` and `haltedAt`; `cancel` gives up a halted call, runs its `defer`s within a budget and keeps the instance; a function of the host's lets its task wait (`Caller.park`) until the host gives `answer` or `fail`, with `startInvoke` beside `start`; the host makes an object of a `pub` struct or class (`create`), reads and writes its fields by name and holds it over a reload (`Value.Object`, `Stale` where its class is gone). What came out through an interface goes back through it; a map that holds objects does not cross. **An instance whose top level did not run to its end takes no call** (`bytecodeFormat` 61, op `top.end`), while a `main` that failed leaves it usable; a command literal ends its child when the host gives the call up. The host's messages name a type as a script writes it. Example `examples/hosts/jobs`; spec 13 rules 1, 2 and 12–16. **Not seen on Linux or macOS**; S10l brings it to the C ABI. **S10l done** — the C library has the building blocks of S10j: what a call used and what halted it (`lyrs_instance_halted_by`), `cancel`, a function of the host's that answers later (`lyrs_call_park`), `start_invoke`, objects made, read, written and held over a reload; `lyrs_instance_idle` lets tasks left behind go on. A load takes its options as a number, the terminal among them (P75). Releasing an instance closes it, which it did not before, so a terminal could stay in raw mode; a running one refuses. `abiLevel` stays 1, since none was released. `tests/c/abi.c` has 418 checks. **Not seen on Linux or macOS**, nor as a static library, nor with a real terminal. **S11 done in the cut of 1.0** (14, S11a–c) — `lyric-script test` (`@Test` in the files named or a package's, `--filter`, `--json`), `explain` (the catalogue is in the program), `fmt` with `--check` and `--diff` (one style, comments stay, formatting twice is formatting once); `std`, `examples` and `bench` stand formatted, and the CI checks them and runs the formatter over a copy of every conformance case. `LYS-CLI0016`, `LYS-CLI0017`, `LYS-SEM0941`. Not checked: `fmt` where a file cannot be written, and that it keeps the executable bit. 1227 tests and 1458 conformance cases in all, seen on Windows with the debug build. **S10k done** — Lyric 5.1.1 in `lyric.toml`, `lyric5.pin` and the example hosts, the tree in its format; the release build compiles without a detour and passes the whole conformance suite, and the CI builds it on every target and holds it to the suite. `bench/README.md`, Messpunkt 5: a program of 6.4 MiB, 10.9 KiB an empty instance; the times are open (P79). P63, P64 and P67 are for 1.x.
- **S12** (14, "Der Weg zur 1.0"): **S12a done** 2026-12-28 — a script loaded with `Vm.load(…, debug = true)` has `Instance.debugger()`:
  breakpoints by file and line, steps into, over and out, `pause` from any thread, frames, variables, globals and the parts of a value, read without
  running code of the script (spec 13 rule 17). The compiler puts `stmt` before each statement, only there a run stops, as it halts for its fuel; a step
  outlives a budget's halt; a reload stays compiled for it. Without the option the compiled code is the same, compared over 13 examples and 39
  modules of `std` (9 more name no module alone and were not compared). `bytecodeFormat` 62. 1261 tests and 1458 conformance cases in all, seen on Windows with the
  debug build; the cases passed with the option on, too, before the review's last changes. Open: the C API does not debug (1.x); what the new arm costs the dispatch loop is
  not measured (P79); a panic in an imported module's initializer names no file (closed, S14a).
  **S12b done** 2026-12-28 — `lyric-script dap` speaks the Debug Adapter Protocol on its standard streams (spec 14 rule 13, `src/tools/dap*.lyr`): it starts this binary
  again as the process of the script, its output on two pipes, and speaks to it over a loopback connection opened with a secret. The script runs in slices of 50 ms, between them
  the requests are answered. `LYS-CLI0018`. What a debugger costs, on a loaded machine and so only a hint: `fib(28)` thirty times 1.04 s with `run`, 2.2 s under `dap` with debugging (P79). Tried
  2026-12-29 in VS Code on Windows: launch, breakpoints, steps, variables, `evaluate`, output, pause, stop, a script that does not compile. Not seen: Linux and macOS. No stop at a panic, its frames are gone when it is reported; the script has no input. 1288 tests and 1458 conformance cases in all, seen on Windows with the debug build.
- **S14** (14, "Der Weg zur 1.0"): **S14a done** 2026-12-29 — `@NonExhaustive` on an enum: a `match` outside its package takes a `_`, so a 1.x may add a variant
  (P76; 13 enums of `std` and the embedding API's have it); spec 18 says what 1.0 promises (P77); a host takes what a script prints, with `output` in
  `Vm.load` and `lyrs_options_output` in C (P80); a top-level frame names its module's file; a debugger shows no name the compiler made. `bytecodeFormat` 63.
  **S14b done** 2026-12-29 — the guide (`docs/guide`, seven chapters), whose pieces the CI runs (`.github/guide.py`); README, CHANGELOG and the spec at 1.0; a host in
  Lyric 5 reads the debugger's results; `LYS-NYI0001` is gone, `[lints]` is refused as a section the manifest does not take. 1309 tests and 1465 conformance cases
  in all, seen on Windows with the debug build. Not seen: Linux and macOS.
  **S14c begun** 2026-12-30, what a first host and its scripts found — the frames of a panic, an error and a halted call as values (`Frame`); of more than 100
  frames the 50 innermost and the 50 outermost; the standard library's frames name their files; a panic in a function of the host's, its `output` too, is the
  script's (`LYS-RT0902`) and no longer the end of the instance; `InstancePhase` is `@NonExhaustive`. Handles are equal and hash by class and number, a type
  with an `equals` of its own is a key only with its `hash`; a block ends at the statement that never comes out; a name nothing declares says which was meant. A VM keeps
  16 modules, the one used longest ago goes first: 300 reloads hold 50 MB where they held 1.27 GB. A load and a reload tell their warnings, and a source with
  warnings is not compiled again (13 ms, was 133); an answer of another type is refused where it is given; a reload names what it lost, and an `int` that becomes a
  `float` keeps its number. A field of a struct is written where its holder can be assigned, `p.pos.x += 1.0`, the struct built anew; what reaches itself prints once;
  an iterator of std's prints its name alone; 120000 elements compile in seconds, their constants found by a map, and a function whose jumps or constants
  lie past the 65536th is refused (`LYS-SEM0943`): their numbers were cut to 16 bits, and such a loop did not end. Wider instructions lift that bound without a
  change of the language and are for 1.x, measured first: an operation more in the loop costs every script. Not built: keeping the old version where a reload's top level fails, since that top level writes into the objects carried over and
  calls the host; a bound of modules the host sets, and `compile` telling its warnings, only add and are for 1.x.

## Working mode

Decided 2026-10-28 (14): **autonomous, as on the Lyric 5 line** — Claude plans each slice and
implements it, commits and pushes per slice, opens a PR per milestone, reads CI itself and
merges green PRs; the maintainer reviews and releases at milestone boundaries. Watched: whether
the understanding of the code keeps pace with its size.

## Environment

- **Lyric 5 is the stable release [`lyric5.pin`](lyric5.pin) names** (5.1.1 since 2026-12-28):
  `lyric.toml`'s `toolchain` picks it on a developer's machine (`lyric toolchain install 5.1.1`), CI
  fetches its archive and checks it against the release's `SHA256SUMS`. Raising it is one line in
  each of the two files.
- No builds while a measurement probe runs.
- Findings in Lyric 5 go to `lyriclang/lyric` as issues, not as workarounds here.

## Requirements on Lyric 5

| # | Requirement | State |
|---|---|---|
| A1 | several Lyric 5 libraries in one process | door (dynamically loaded native modules) |
| A2c | exact toolchain pin | **met** (2026-12-10): `toolchain = "5.1.1"` in `lyric.toml`, the release's archive in CI |
| A2d | unchecked element access on the hot path | not yet: measurement point 1 missed 5× (4.3×), the ratchet binds at measurement point 3 — open point |
| A3 | instance attribution in the GC | door (live memory limit per instance) |
| A4 | one card mark for a 16-byte store (interface values) | filed: lyric#610 (open); V3 decided without it at measurement point 1 |
| F1 | a bug: a field of type `List<Map<…>>` does not lower (LYR-ICE0002) | fixed (lyric#612, closed); the checker still holds its scopes in a class of their own (P78) |

## Open points for the maintainer

Collected while working autonomously; each one waits for a decision, none blocks the next slice.

| # | Point | Since |
|---|---|---|
| P1 | File A2d with Lyric 5 now (measurement point 1 missed 5×), or only if measurement point 3 misses? The call path is Script's own lever first. | S1h |
| P2 | `>` and `>>` kept out of 09 NL rule 2, because they close type arguments too (recorded in 09 as a precision; spec 1 D1). | S2b |
| P3 | `Name {` opens an initializer only after a capital name (spec 2 D4): with line ends instead of `;`, Lyric 5's rule (what ends the first value) cannot tell an initializer from a trailing block. | S2c |
| P4 | **(closed, S10i)** The compiler runs on a stack of its own (`src/stack.lyr`, 512 MiB reserved, committed as it is touched); nesting is bounded at 128, a chain at 2000 links. *Before:* The parser's nesting bound is 64 (spec 2 D6), below Lyric 5's floor of 128: measured, the parser overflowed a test's task at 95 levels. Raise it by a stack the compiler chooses, once Lyric 5 lets a task choose its stack? *S3h:* the expression spine had grown to about 35 KB a level at -O0 (every temporary of every arm has its own slot) and overflowed the 2 MiB debug task at 60 levels on three targets; its arms moved into methods of their own, 14 KB a level now. The statement spine (`parseStmt` 20 KB, `parseIf` 12 KB), the checker's (`expr` 24 KB, `binary` 15 KB) and the code generator's (`to` 26 KB) are as large: main's 8 MiB holds 64 levels of each, a 2 MiB task about 60. | S2c |
| P5 | A parameter's default is filled in where the call stands, so it cannot read the parameters before it (Lyric 5 §8.1.1 rule 2 lets it). Evaluate defaults in the callee (S3), or keep the narrower rule? | S2d |
| P6 | After a lexical or syntax error the checker does not run, so a file reports its first kind of fault only. Check the parts that parsed? | S2f |
| P7 | An unclosed `(` or `[` swallows the line ends after it (09 NL rule 1), so the parser's recovery skips the rest of the file. | S2c |
| P8 | A global of the script takes its value where it is declared (`SEM0903`): definite assignment cannot follow a function that reads it. Allow `var g: T` at the top where no function reads `g`? | S3b |
| P10 | Arms of a `match` stand apart by `,` or a line end; a line that begins with `.` goes on the line before (09 NL rule 3), so a value arm before a `.Variant` arm needs its `,` (`LYS-PAR0035`, with a hint). Lyric 5 requires the `,` always. Keep the leniency, or require `,` as Lyric 5 does? | S3d |
| P11 | The bytecode cache's key is the source, the toolchain's version and the format (11 Fmt), so a compiler changed within one version gets the old bytecode back: a control in S3h stayed green until the cache was fresh (the check script now sets one). Only a development build meets it; add the build's identity (its binary's hash) to the key, or keep the design's key? | S3h |
| P12 | A type parameter whose constraints declare associated types is never shared: each argument gets a copy of its own, since an answer's slots differ by type (`IntBox`'s `Item` an `int`, `StrBox`'s a `string`). A deviation from 11 Gen's sharing for reference types, recorded in 05 rule 11; sharing by the answers' shapes would need descriptors for the answers in the copy. Keep, or share by shape later? | S3i |
| P13 | `id<int>` as a value: a `<` after a name opens type arguments where its `>` is followed by what no comparison goes on with — `(`, a closer, `,`, a line end, `.`, `==`, `!=` (C#'s set, narrowed; 03 rule 12). Lyric 5 writes the rule for a call only. Keep the set? | S3i |
| P14 | A call through an interface member that writes no `throws` throws what the member's implementations in the script throw (S4c). 05 K names `Error` for function values, host and native modules only; "anything" for members would make `e.message()` break every written `throws`. A host-provided implementation (S8) is not in the union — it would have to write its set. Keep the union, or ask members to write `throws`? **S8f3b:** a function of the host writes its set, errors of the host named in `throws`, and that set is all it throws; the question for members of the script stays open. | S4c |
| P15 | A `return`, or a `break`/`continue` to a loop outside it, in a defer's body is refused (`LYS-SEM0904`, S4e): the defer runs on the error path too, where the jump would drop the error. Lyric 5's spec does not say what such a jump does (its 06 §5 is silent, its compiler treats a defer's jumps as not the loop's). Keep the refusal, or take Lyric 5's answer once it gives one? | S4e |
| P16 | A frame of an imported module's function names its file below the root, `at f (util/deep.lyrs:2)`; the entry's frames keep `(line n)` (S5a2), so a single script's report reads as before. Lyric 5 names the file in every frame. Keep the mixed form, or name the entry's file too? | S5a2 |
| P17 | `spawn`, `yieldNow`, `sequence`, `Task`, `TaskStatus`, `Coroutine` and `Cancelled` stand in the prelude (S6a–S6b3), and so do `TaskScope`, `PanicInfo`, `Channel`, `ChannelClosed`, `Semaphore`, `Select`, `Selection`, `Duration`, `sleep`, `Timer`, `TimedOut` and `withTimeout` (S6c–S6d); Lyric 5 has them in `std.task`, `std.sync` and `std.time` (10 §2), `sequence` in `std.core`, and 07 V3 I8 lists the prelude without them. Keep them in the prelude — a script starts tasks without an import — or move them to `std.task` with the std core (S7), as Lyric 5 does? | S6a |
| P18 | Generic interfaces (`interface I<T>`, Lyric 5 §5) were never built and had no clock: 03 adopts Lyric 5's generics, the parser refuses `interface Maker<T>`, and no plan line names them (found in S7b2b, needed by `FromArrayLiteral<T>`, `FromIterator<T>`, `Contains<T>`). Clocked now to S7c, where `FromIterator` needs them, with `FromArrayLiteral` and a list as an interface value. Say if they should be an earlier slice of their own, or if Script keeps associated types (`type Element`) instead — a deviation that would need deciding. | S7b2b |
| P19 | The operator interfaces of 05 D6 (`Add<Rhs = Self> { type Out = Self }` …, `Neg`), `++`/`--` as expressions, `+=` derived, `Equatable`/`Ordered`/`TotalOrder`/`Contains` as interfaces and conversion through `From`/`Into` had no clock: the S3f note sent the operators "with S3h", S3h did not take them, no plan line names them (found while cutting S7c4c3: `i++` is PAR0001, `:: Add` SEM0078). Clocked now: comparisons and operators to S7c5, before `std.iter` (now S7c6), whose `sort` needs `TotalOrder`; `From`/`Into` with 05 §13 rule 9 to S7f. Say if they should come elsewhere. **Built (S7c5, S7f3).** | S7c4c2 |
| P20 | Default type arguments (Lyric 5 03 §9.1 rule 5, T18: `interface Add<Rhs = Self>`) had no clock: the Script design adopts them (03 "Generics … Default-Typargumente"), the spec took §9.1 rules 1–3 alone, no plan line names them (found while cutting S7c5c — `Add<Rhs = Self>` is PAR0004). Clocked now to S7c5c1, before the operator interfaces that need them. Several instances of one generic interface at a type (Lyric 5 05 §3 rules 4–5, answers per instance §8 rule 3), which 05 rule 13 gave only "S7", are clocked to S7c5d. | S7c5b |
| P21 | The prelude grows with S7, and every program checks it: a cold `hello` (a fresh cache, the debug build) went from about 91 ms (median of ten, S7c4c1) to about 121 ms (S7c5c1) as FromIterator, the blanket blocks, Equatable's list block and the scalars' Ordered blocks came; S7c5c2's operator blocks add more — about 190 ms at S7c5d, 212 at S7c6a. `std.iter` (S7c6b1) is loaded only where a program names an adapter: always loaded it took a cold `hello` to about 330 ms. The ratchet (cold ≤ 50 ms, design 11) is the release build's and was not measured here. Clocked to S7k (measurement point 3): measure the release build; past the ratchet, check a prelude body only where it is used, or keep the checked prelude in the cache. S7e1's string and character members in the prelude: about 141–157 ms before, about 179 ms after (median of ten each, the same machine and hour). S7e3a's `StringBuilder`, `Display`, `Debug`: about 263 ms before, about 280 ms after (the machine slower that hour; the scalars' five `Display` blocks about 5 ms of it). S7e3b: about 283 → 300 ms (twenty alternating rounds), the tuples' seven `Display` blocks about 13 ms of it — measured alternating, since ten runs in a row hid them under the machine's drift. S7e4b's `Format`: about 313 → 328 ms, the scalars' five conformances about 8 ms of it. S7f1b's number tower: about 367 → 441 ms always loaded (thirty alternating rounds), so it is added only where a module names it (`std/numbers.lyrs`): `hello` level with S7f1a again. Timed by phases, parsing the prelude alone takes about 140 of about 430 ms of a cold `hello` — the place to start at S7k. `import std.time` by phases (S7h6b; a copy with timers, five cold runs each): at 669, 791 and 1160 lines it loads in 45/55/140 ms, checks in 280/345/525, generates in 34/41/74, verifies in 24/29/67 — linear, about 0.5 ms a line to check and about 1 ms a line in all in the debug build (S7h5b's estimate of 0.23 was too low). A cold run with `import std.time` takes about 1.2 s in the debug build. **Measured at S7k2 on the release build: `hello` 35.5 ms cold, 4.6 ms warm — both ratchets hold.** By phase (callgrind, cold): check 71 % (the inference of error sets alone 17 %), parse 25 %, writing the cache 24 % — 21 % of it `opNumber` building `Op.all()` per instruction, fixed in S7k2b (30.1 ms). Decided by recommendation: nothing more must get cheaper for the start before 1.0; the next levers (error-set inference, the collector at 37 %, `Thrown.none()`, `nativeNamed`) are listed in 14 with a clock at S15. | S7c5c1 |
| P22 | A block on one instance (`extend Box<int> { … }`, 05 §13 rule 1) holds one member of a name: a second is `LYS-SEM0121`, where Lyric 5 08 §1.2 lets a scope's members share a name by count, and S7c5d gave every other block that. The instance's own members are kept apart from the template's (`ownMethods`), and a set over both would have to say which one a copy of the template reaches. Clocked to S7f, with `From`/`Into` — the first place a block on one instance is likely to hold two conversions. **Built (S7f3).** | S7c5d |
| P23 | The synthesis of `Clone` and `Default` (design 09 Syn: the compiler's fixed list — `Equatable`, `Hashable`, `Ordered`, `TotalOrder`, `Debug`, `Default`, `Clone`, `Identity`, `Codable`) had no clock: S3h took `Equatable`, `Hashable` and `Debug`, S7c5 the orderings, S10 `Codable`, and no plan line names `Clone` or `Default` (found while cutting S7c6 — `cycle()` asks for a `Clone` iterator). Clocked now to S7c6c, with `cycle()`. Done in S7c6c1. | S7c5d |
| P24 | A range is a value in Script (S7c6a). Lyric 5's `Range<T>` is a struct with `var` bounds that is its own `Iterator`: walked, it changes, and a `let` range is walked through a copy. Script's structs never change (02 T7), so the range is an `Iterable` whose `iter()` gives a new `RangeIter<T>` — `for` over one range twice walks it twice, as Lyric 5's copy does —, but `r.next()` and `(0..n).map(f)` are refused (`LYS-SEM0012`) where Lyric 5 takes them; `(0..n).iter().map(f)` is the form. The other way, a class walked in place, would leave a range a `for` walked empty the next time, silently. Decided by recommendation; say if a range should be its own iterator (a class that `for` copies first). | S7c6a |
| P25 | Lyric 5's numeric interfaces — `Num`, `Signed`, `Integer`, `Float` (12 §Numbers: `Num` with `zero`, `one`, `isZero`; the scalars conform) — have no line in the Script design and no clock: a generic `fn total<T :: [Num]>` does not port, and `sum()`/`product()` (S7c6b2) stand on `int` and `float` items alone, Script's two numbers (02 T1). Clocked now to S7f, the numbers: the interfaces for `int` and `float` (and `BigInt`), `sum`/`product` moved onto `Num` there. Say if Script should not have them. **Built (S7f1b, S7f1c).** | S7c6b1 |
| P26 | A sort whose comparisons run in Script is slow: 100 000 ints through `sortBy` and a lambda take about 18 s in the debug build (warm cache), about 10 µs a comparison — three VM calls each —, where the VM's own sort of the same list takes about 40 ms (S7c6c2). The VM sorts lists of `int`, `char`, `float` and `string` itself; a struct's `sort()` and every `sortBy` pay the call path. Clocked to S7j (the VM's call path) and measured again at S7k; the release build was not measured. | S7c6c2 |
| P27 | How a native `Map` reaches the program's `hash` and `equals` (S7d cut). Script's design puts `Map` and `Set` in the VM (12 Src), but the VM runs in one loop: a call from inside a native operation back into Script would need a nested run, which a `yield` in a `hash` breaks. Decided by recommendation: the VM keeps the entries in insertion order and a hash table over them and answers the places of the entries with a given hash; Script computes the hash and compares the candidates — keys of `int`, `char`, `bool` and `string` the VM hashes and compares itself, without a call. The other ways: a nested run (re-entrant VM, `yield` refused in a key's members), or the map in Script as Lyric 5's `std.collections` is (no native table — against 12 Src). Say if another fits better. **Built (S7d2) without the last part:** the entries lie in Script lists in their order, the VM keeps only the places under each hash; every key, an `int` or a `string` too, is hashed and compared in Script (a `Hasher`, two natives, the comparison). Whether the VM's own way for those keys pays is measured with P21 (S7k), not built ahead of it. | S7c6d |
| P28 | **Built (S7d4).** `import std.collections { Map }` was refused (`LYS-RES0003`): `Map` is the prelude's in Script, and the prelude is no module to import from. Lyric 5's prelude passes `List`, `Map` and `Set` on from `std.collections` (`pub import`), and Lyric 5's own modules import them by name — code ported from them stops here. Decided by recommendation, clocked to S7d4 (when `Set`, `Deque` and `Heap` complete the module's names): the import is accepted and binds the prelude's declarations; a name the module does not have stays `LYS-RES0004`. Say if Script should keep refusing it. | S7d2 |
| P29 | A string is no `Contains<char>` to a constraint (S7e1). Lyric 5 makes it one through an empty block, `extend string :: [Contains<char>] { }`, whose member is the string's generic `contains<P :: [Pattern]>` bound at `char`; Script's checker takes no generic member as a conformance's witness, and a second `contains` beside the generic one is two members of one name (`LYS-SEM0121`). Decided by recommendation: `c in s` asks the string's `contains` directly; a generic `fn f<T :: [Contains<char>]>(t: T)` does not take a string. Say if a generic member should answer a conformance (a witness bound at the interface's types). | S7e1 |
| P30 | `x.debugTo(out)` through a type parameter or a `Debug` value appends the Debug form; a `debugTo` the type writes itself is reached on the type alone (S7e3a). Every value is a `Debug` (03 Eq), so a table would need a `debugTo` slot for every type — filled in every program that calls it, as S7c6c2 measured for `join`. Decided by recommendation: the compiler writes `debugTo` from `debug()` where the type is not known; a type's own `debugTo` and its `debug()` give the same text by Lyric 5's contract. Say if a type's own `debugTo` must be reached through a parameter. | S7e3a |
| P31 | **(closed, S10k: Lyric 5.1.1 fixed lyric#667; the release build passes all 1458 cases on Windows, and the CI has a job for it on every target)** **The release binary cannot be relied on, and no CI job builds one.** `lyric5 build --profile release` fails 39 of 582 conformance cases where debug fails none: under `-O2` a reference on the stack is split at a byte of another enum variant, the scan does not see it, and a live object is overwritten (lyric#667). Until S7f2 it did not even start: Lyric 5's entry check reckoned `runTask` past a task's 256 KiB (lyric#668; the natives moved out, it still asks for 217 KB, so a new instruction can do it again). Both are Lyric 5's to fix. **For you:** does 1.0 wait for lyric#667, or should it ship on the debug profile? Once fixed: bump `lyric5.pin`, run the suite on release, add a release job to the CI. | S7f2 |
| P32 | **`x + 1` on a `BigInt` is refused** (`LYS-SEM0003`): an operand is no place with a target type (03 Lit), so a literal there stays an `int`, and `BigInt` takes only `BigInt`. It is what the design says and it is written in spec 12 rule 16, pinned by `an_int_is_no_operand_of_a_big_int`; the cost is `x + BigInt.one`, or `x + BigInt.from(1)` for any other number. A literal past `int64` stays `LYS-PAR0007`; `BigInt.parse` is the way. Widening later is additive. **For you:** is that the 1.0 you want? I would keep it. | S7f4 |
| P33 | **No older heavy native charges the budget.** 01 S5c and the plan say a native knows its cost and charges it first; only `BigInt` does. `sort`, `repeat`, `replace`, `split` and their kin run to the end on any budget, so a sandboxed script can spend far more than it was given in one call. Proposal: audit them with S8, which builds `resume`, using `charge`. **Built (S8b4):** every native over text and every sort pays before it starts (12 rule 42); `replace` and `split` are Script and pay fuel. | S7f4 |
| P34 | **An operation dearer than one `resume` gives never gets through.** A native stops before it works, so a loop of `resume` with a small grant repeats the stop forever. S8 has to say what happens: the grant accumulates, or the host gets told how much the call asks. **Decided and built (S8b1, by recommendation):** grants add up — what was left at the halt stays for the `resume`, so a dearer native gets through after some; rejected: telling the host what the next step needs. | S7f4 |
| P35 | **`std.random.system` is a module Lyric 5 does not have.** Rights hang on a module, and 01 S8 wants the seeded generator free and the system's behind `os`, so the free `nextInRange`, `nextFloat`, `shuffle` and `Random.fresh()` left `std.random` for it: code moved from Lyric 5 changes an import, and `fresh` is a free function there. The alternative is rights per member, which 01 S1 does not have. I'd keep it. |
| P36 | **Nothing makes a `match` over `IoErrorKind` write its `_`.** Lyric 5 marks the enum `@NonExhaustive`, Script has no such mark, so a `match` that names every kind today breaks when a release adds one, and §12 rule 19 only says so. A general mark is a language feature 01 does not have, for one enum so far; I'd leave it, and add the mark if a second enum needs it. |
| P37 | **An iterator's default member stays "throws anything" under a written `throws`.** `s.split("/").count()` goes through `this.next()` over all implementations of `Iterator`, one of which is a function value's, so a function that writes `throws IoError` must catch it. Per-call sets (S7g5) settle a type parameter's member, not `this` in a default member. Fix when a real program trips on it, or carry `this`'s type through the default's set the same way; the cost is more `Through` entries in every checker run. |
| P38 | **A method of a `std` module named like an iterator adapter loads `std.iter` for everyone who imports the module.** `this.take(` in `std.fs` cost every `import std.fs` 283 ms cold (S7g6), found only because a prediction missed. The loader reads names (`namesIter`), so too many is a cost that nothing reports. Before 1.0: have the check fail when a `std` module loads `std.iter` without calling an adapter, or load by what the checker resolves. |
| P39 | **`fs.glob`'s API has no model in Lyric 5**: decided in S7g6 after Python's `glob` and the shell (§12 rule 24). Worth the maintainer's look: no escape other than a class, dot names left to a part that says them, `**` following no link, `..` by the text. |
| P40 | **`os.envs()` answers `(string, string)[]` in the byte order of the names, not Lyric 5's `Map`** (S7h2): a `Map` in `std.os` loaded `std.collections` for every program that imports `std.os`, +170 ms cold. Worth the maintainer's look: the deviation, or a loader that pays for the collections only where a program reaches them. |
| P41 | **A pipe read or console read a cancel ended goes on as a Lyric 5 job and may take the next bytes, which are then lost** (S7h3, §12 rule 27): the wait natives run on a detached job with no handle to stop it. A reader that goes on reading after a timeout reads at that risk. Fix needs a job that hands back what it took, or a read that Lyric 5 can stop. |
| P42 | **A program that compiles a class meeting both `Reader` and `Writer` pays ~+100 ms cold** (S7h3): `import std.io { ByteBuffer }` with one use 425 → 522 ms; a user module with one class of each 425 → 533; either alone costs nothing measurable. `std.process`'s two pipes pay it for every importer (+110 of its +187). Cause not found: the debug binary carries no symbols for perf. Next step: a build with symbols, profile the two variants. |
| P43 | **Script has no attributes, and no slice of the plan has a clock for them** (found in S7i1): design 09 At decides kinds 1 and 2 like Lyric 5 — data attributes readable through reflection, the closed list `@Deprecated`, `@Test`, `@Bench`, `@MustUse`, `@NonExhaustive`, `@callerExpr`/`@callerLine`/`@callerFile`, `@Allow`/`@Warn`/`@Deny`, `@Shared` — but the parser knows no `@`. `std.test`'s assertions therefore write `got 2` where Lyric 5 writes `xs.length() = 2`. Clocked by recommendation to **S11**, with `@Test` and `lyric-script test`, which need them first; kind 1 and its reflection (`f.attribute<T>()`) with `reflect` in S10. Say if another place fits better. | S7i1 |
| P44 | **`string` is no `Contains<char>` in Script** (S7i1): Lyric 5 writes `extend string :: [Contains<char>] { }`, its generic `contains<P :: [Pattern]>` meeting the member at `P = char`; Script's checker refuses that (`LYS-SEM0042`) and reaches `c in s` through a case of its own. So `assertContains("abc", 'b')` of Lyric 5's documentation is `LYS-SEM0028` in Script. Clocked to S11 with the rest of `std.test`: a generic member meeting an interface member at an instantiation, or a member of its own. | S7i1 |
| P45 | **A write through a module's name is refused with the wrong words** (found in S7i3a): `kept.count = 5`, `kept` an imported module, says `LYS-SEM0002` "nothing in scope is named 'kept'". Whether Lyric 5 lets a module write another's `var` through its name, and so whether the refusal is right, is not read yet; either way the message names the wrong thing. Clocked to S7k: read Lyric 5 §4, then allow the write or refuse it with its own words. **Built (S7k3).** Lyric 5 refuses `kept.count = 5` (`LYR-SEM0019`, though its words say `count` is no `var`) and writes a `var` through `import kept { count }`; its design does not decide it (07 V5/V6), filed as lyriclang/lyric#705. Script does the same and says how: `LYS-SEM0019` "'kept.count' is not written through its module's name: import 'count' to write it", a `let` and a `private` binding named as such (04 rule 5; two cases). If #705 decides to allow the write, Script follows. | S7i3a |
| P46 | **(closed, S10k: the release build takes under three minutes without a detour)** **The release build needs a detour** (S7j): the whole package is one C unit of 32 MB; `zig cc -O2` takes 207–414 s on it, and Lyric 5 stops each call at a fixed 5 min (lyriclang/lyric#699). S7j built with a wrapper around `zig` that compiles that unit without a limit. Release runs also need their oracle while lyriclang/lyric#667 and #668 are open. Clocked to S7k (its bench runs on the release build) and to the 1.0 release. **S7k:** the cache is filled by the debug build of the same commit (`bench/suite.py --prefill`), so the release binary only runs bytecode; base and prefill agree to 0.01 %. | S7j |
| P47 | **The dispatch loop's register allocation moves with single arms** (S7k1b): `jump.le.i`'s arm with its fuel path — own arm or folded into `jump.lt.i` — makes the C compiler spill more across the whole of `runTask` (dispatch head 20 → 24 machine instructions, `MoveR`'s card mark two reloads more): `words`, `map`, `strings` +3–6 % instructions though their bytecode got shorter, while an unused arm `pc += 1` moves nothing (variants M, E, C, R in 14). S7j saw the same (~60 instructions per VM op). Clocked to S7k: decide whether a cut restructures the loop so that its hot values do not depend on every arm (fewer live values across the `match`, the rare paths out of line), or whether S7 closes on the ratchet as it stands. **Decided in S7k (by recommendation): S7 closes on the ratchet as it stands.** `jump.le.i` went out again (decision G in 14): the VM is byte-equal to f20cd9d, the fused comparisons use `jump.lt.i` alone, and the ratchet holds (5.18×, 5.13×). What stays: the wall time moves with the binary's layout too — the hand-written `objects`, same VM source and same instructions, runs 17 % slower on G than on f20cd9d — and WSL has no hardware counters to show it. From now on every change to `runTask` is measured with the `.lyrsasm` control (14, method). Clocked to S15: the 1.0 measurement decides on the restructuring, on hardware with counters. | S7k1b |
| P48 | **(closed, S10k: `topwords` compiled cold ten times of ten; the embedded release library loads from source)** **The release build cannot compile a target program** (S7k2): `topwords` (`examples/targets`, `import std.fs`) crashes cold in every run and every directory — SIGSEGV in `Checker.resolveNamed`, a string the collector freed; the debug build runs it. The lyric#667 family (a reference split on the stack under `-O2`), here independent of the path; the case is on #667. CI builds debug only, so it sees nothing. Clocked to S15: no 1.0 release while the release binary cannot compile its users' programs — either #667 is fixed and pinned, or 1.0 ships a build that does not split references (the profile to decide then). *S8 close:* the same family stops the embedded compiler: a release `liblyric_script` that loads a script from its source ends in a stack overflow inside the export (`bench/embed`, Messpunkt 4); from bytecode it runs, in 1.55 ms. | S7k2 |
| P9 | Script's own codes moved from 0100 to **0900** (spec 16 rule 1): from 0100 they took numbers Lyric 5 uses (its `SEM` reach 0232; `SEM0101`/`0102` are the label codes Script needs in S4), and the catalogue already mirrored Lyric 5's 0106–0226. Done in S3b; say if another range suits better. | S3b |
| P49 | **The Lyric 5 on the maintainer's machine does not build this tree** (found 2026-12-10): `lyric 5.0.0` on Windows refuses it with 46 errors — `LYR-PAR0066` twelve times (`:: [I, J]` is `:: I & J` there), `LYR-SEM0012` 32 times, `LYR-RES0009` twice; `lyric5.pin` is still `c2e88a96`. The review behind SC therefore read the sources and ran nothing. **Built (2026-12-10):** the maintainer chose the newest stable release; the tree is ported to 5.0.1 and its 382 tests pass. | 2026-12-10 |
| P52 | **A `Json`'s accessors are methods** (SCe, 2026-12-14): design 02's ETL program writes `data["total"].int ?? 0`, and Script has no computed member — a method read without `()` is a function value. Built as `j.int()`. **Decided (2026-12-14, the maintainer): methods stay**; design 02 writes the `()`. | 2026-12-14 |
| P53 | **(fixed 2026-12-15)** **The checker overflows its stack** on `enum R :: [Equatable] { Leaf, Many(Map<string, R>) }` compared with `==` (`Checker.notEquatable`/`conformsDirect`, found in SCe): deriving `Equatable` for an enum that holds itself through a `Map`; through `R[]` alone it is fine. `std.json` writes `equals` by hand. Clocked to **SCk**: a fix with its test. | 2026-12-14 |
| P54 | **(fixed, S8: the literal kills its child before `Cancelled` goes on, 08 rule 7.3; an abort kills every child; `Command.output()` and `status()` leave theirs, as Lyric 5's do)** **A cancelled command literal leaves its child running** (SCf, 2026-12-15): the wait throws `Cancelled`, nothing ends the process. | 2026-12-15 |
| P55 | **(settled, SCk: `/v:off` stands before the line, so delayed expansion, where a machine turns it on, puts no variable into an argument; a raw-argument option of Lyric 5's `Command` stays to be filed)** **A batch file's line travels in a variable** (SCf, 2026-12-15): Lyric 5's `Command` quotes every argument by `CommandLineToArgvW`'s rules and has no raw line, which `cmd.exe` does not read; so the line is `%LYRIC_SCRIPT_BATCH_LINE%`, expanded once. Arguments with `"` or a line end are refused. A finding for Lyric 5: a raw-argument option on `Command`. Clocked to **SCk**: filed there, and a check under delayed expansion (`cmd /v`, set by the machine's registry). | 2026-12-15 |
| P56 | **(settled 2026-12-15: the rule is the grammar's, D4 rule 1; the message now says so)** **A struct with a lower-case name has no initializer** (found in SCi, 2026-12-15): `struct pth { x: int }` and `pth { x = 5 }` is "'pth' has no 'new'", in a script file too. Clocked to **SCk**: a fix or the rule that says so. | 2026-12-15 |
| P57 | **A one-liner's parse error at its end points at the loop** (SCi, 2026-12-15): `-n -e 'foo('` is reported at the closing `}` the toolchain wrote (`<-n>:7:1`). Clocked to **S11** (the diagnostics' polish). | 2026-12-15 |
| P58 | **(closed, S10k: `derive.lyrs` runs in release and gives the recorded output)** **The release build does not compile a script, with Lyric 5.0.2 too** (SCj): `lyric-script` built with `--profile release` runs `hello` and refuses `derive.lyrs` with `LYS-SEM0003 … derive.lyrs:843:25` (the file has 77 lines) — the compiler built in release miscompiles itself (P31, P48, lyric#667). No release number exists for SC. The cause is known and filed: under `-O2` an enum's reference is split on the stack and the collector misses it (lyric#667, open; nothing in 5.0.2 for it). Nothing is left to find on this side: it is fixed in Lyric 5, or S13 ships a build that does not split references. Clocked to **SC0f**, which measures again with the toolchain of that day. | 2026-12-15 |
| P59 | **`Zone.local()` is UTC on Windows** (SCj): `Instant.now().toDateTime(Zone.local())` prints `…Z` where the system stands at +01:00. Not a bug of this repo: it is Lyric 5's rule (12: `TZ` where set, else `/etc/localtime`, else UTC), and the VM asks Lyric 5's `Zone.local()`. A script on Windows sets `TZ` to a POSIX string. Reading the system's zone there is Lyric 5's to add; Script takes it with the pin. | 2026-12-15 |
| P60 | **(the repeated option is built, SCk2b; a required one stays out, 15 C1)** **`main` has no required and no repeated option** (SCj): a parameter without a default is an argument, so `--script X` that must be given is a `?string` checked by hand, and `--binary a --binary b` is forty lines over `args`. Clocked to **SCk2**: `name: T[]` that is not last as an option given several times; a required option stays out unless the maintainer wants it (15 C1). | 2026-12-15 |
| P61 | **(fixed, SCk2b)** **An empty list at an indexed place has no type** (SCj): `samples[vm]![p] = []` is `LYS-SEM0060` though the map says what it holds; `[] as T[]` neither. Clocked to **SCk2**. | 2026-12-15 |
| P62 | **(fixed, SCk2b)** **Three diagnostics mislead** (SCj): `let quote = …` is "a binding without its name" (`quote` is a reserved word, unsaid); `() => string` as a type is "a tuple has two elements or more" (the type is `fn() -> string`); `f(a, errors = true)` is "nothing in scope is named 'errors'" (a named argument is `errors: true`). Clocked to **SCk2**. | 2026-12-15 |
| P63 | **(the first five built, SCk2a and SCk2b)** **What a script reaches for and the library lacks** (SCj): `round(x, digits)`; `median`, `geomean`, a percentile; a `Json` of a plain value (`json.of(n)` — six wrappers per script today, `Codable` is S10); `Output.text()`; `tempDir(prefix)`; `os.uname()`, the load average, a child's CPU time (`ExitStatus` has none; `bench` wraps GNU `time`, Linux only). Clocked to **SCk2** for the first five, **S10** for the three of the system. | 2026-12-15 |
| P64 | **A command literal has no environment, no directory and no file for its output** (SCj): each falls back to `Command { … }`; `2>&1` has no counterpart. Clocked to **S10**: a decision whether `Command` gets short forms, the literal stays as it is (15 C2). | 2026-12-15 |
| P65 | **(settled with SC0d: `self.` needs a package and a file under its `src/`; a script without one imports what lies beside it, and `bench/startup` keeps its twenty lines)** **A script imports only what lies beside it** (SCj): `bench/startup/run.lyrs` cannot import `bench/measure.lyrs` and repeats twenty lines. SC0d's `self.` needs a manifest. Clocked to **SC0d**: whether a script without a manifest may name a module above it. | 2026-12-15 |
| P66 | **Smaller things of the language a script trips over** (SCj): no `(a, b) = (b, a + b)`; no `{ (k, v) => … }` on a lambda over tuples (**built, SC0h**); a parameter cannot be bound again narrowed (`let x = x!`); a tuple is not taken where one of optionals is expected. `if (let …)` as an expression comes with SC0c. Clocked to **S14** (the guide says what to write) unless the maintainer wants one built. | 2026-12-15 |
| P67 | **What the comparison with Lyric 5.0 leaves to later milestones** (SC0f): `Result<T, E>`, `Result.of`, `r.get()`, designed in 05 and not built → **S10**; attributes with `@ForbidImport` to decide, the lint `LYS-SEM0200` (a type parameter nothing names), `--color`, `--absolute-paths`, `--max-errors`, `-C` → **S11**; the pin's development form `-dev.<day>`, any other suffix refused → **S13**; a check of the grammar and of the codes' coverage by cases (`tools/grammar.py`, `tools/check_coverage.py` in Lyric 5), findings after a syntax error with a safe fix, `Box<T>` of design 09 Cmp (refused with a hint since SC0h) → **S14**. | 2026-12-17 |
| P68 | **A constant of a generic type is one per type** (SC0h): `static let size: int = 4` in `struct Grid<T>` is read as `Grid.size`. In Lyric 5 it is one per instance and read on an instance; the bare name is `LYR-SEM0063`. Following it needs `Grid<int>.size` as an expression and a constant for each copy. A deviation of 03 until decided; clocked to **S14**. | 2026-12-17 |
| P69 | **(closed, S10d1)** **An attribute's argument cannot be a `let` constant** (S8f1): 09 At allows literals, `let` constants and variants without payload; the checker takes the first and last only (`LYS-SEM0066` on a constant's name). No attribute of S8 needs one — `@Requires` takes a string. Clocked to **S10** with the data attributes (kind 1), whose arguments are where a named constant pays. | S8f1 |
| P70 | **`sleep` makes a script without rights depend on the wall clock** (S8g1): 01 S8 says an instance without time, randomness and I/O rights is deterministic, and time is the right `os` — but `sleep` and `Duration` are the prelude's, so the order in which tasks interleave around a sleep depends on how fast the rest runs; a deadline budget likewise. Spec 13 rule 9 promises the seeded hashes only. Decide: virtual time for an instance (a sleep advances a clock of its own, like a simulation), `sleep` under `os`, or the narrower promise written down. **Decided (S8 close, by recommendation):** the narrower promise, written in spec 13 rule 9 and 01 S8 — an instance without rights is deterministic in its values and, with a seed, its hashes; how its tasks interleave around a `sleep`, and a deadline, follow the wall clock. Rejected: virtual time — a mod that waits a frame has to wait one; `sleep` under `os` — every script that waits would need a right, and the deadline shows the host the time anyway. | S8 close |
| P71 | **(closed, S10k: the check costs 0.42 ms of `hello` and 1.8 ms of `topwords` in release, under 1 % of a cold run: it stays everywhere, and design 01 S10 is the wider promise)** **The compiler checks the structure of all its output** (S8 close): `compileLoaded` runs `check(module)` on every compile, where 01 S10 says the check runs in tests and in the debug profile only. It is part of what a load from source costs (Messpunkt 4: 267–278 ms in debug, release not measurable, P48). Decide: run it under the debug profile only, as 01 S10 says, or keep it everywhere and write the cost down. | S8 close |
| P73 | **No `https`** (S10g): Lyric 5 has no TLS, so `std.net.http` speaks plain HTTP, and `https` needs a `transport` a script cannot write today. Most services a script calls speak only `https`. Ways: TLS in Lyric 5 (a request upstream), the system's own library behind natives (SChannel, OpenSSL, Secure Transport), or a transport over the system's `curl` under the right `process`. To decide before 1.0. | S10g |
| P74 | **Some long programs compile slowly** (S10i, debug build): 3000 `defer`s in one function 44 s, a chain of 2000 interfaces 337 s, frontmatter nested 200,000 deep more than 100 s. No crash, and no program anyone writes; but a host that compiles text of strangers has no bound on the time. Either the walks become linear, or a load gets a budget of its own. | S10i |
| P75 | **(closed, S10l: an option of the load)** **A C host cannot give its terminal** (S10h): `load` of the C ABI has no option for it, so `TermSession.enter()` is `Unsupported` there. An option in the load's options struct, when a host asks for it. | S10h |
| P72 | **(closed, S10b2)** **A generic member of an interface does nothing when called through a constraint** (found in S10b): `fn use<D :: [Maker]>(d: D): string = d.make(5)` with `fn make<T>(x: T): string` never ran the body and gave what the register held; a default body's `this.make(x)` too. Calls on the concrete type and static members were right. Older than S10. **Cause:** the call dropped the member's type arguments and ran the conformer's generic template, whose body only a copy resolves; no table slot was empty. **Fixed:** the call is the copy of the conformer's member at those arguments; an interface with a generic member is generic over `Self`; its table slot holds nothing and the compiler refuses a call left to one; growing copies are `LYS-SEM0197`. Spec 05 rule 10, 9 cases. Found beside it and fixed: a lambda over a list of a type parameter that is not the first read the wrong element type, or hung the compiler. | S10b |
| P76 | **(closed, S14a)** **A library's enum cannot grow** (S14a, from P36): a `match` that names every variant is complete without a `_`, so a kind added in 1.1 would stop scripts that were right in 1.0. More than a dozen enums of `std` now are of that sort (kinds of errors, keys, events, signals). `@NonExhaustive` as in Lyric 5 comes **before 1.0**, for `std`, for packages and for the host's side of the embedding API. | S14a |
| P77 | **(closed, S14a: spec 18)** **Nothing says what 1.0 promises** (S14a): which changes a 1.x may make. Written in "What 1.0 fixes" below, a chapter of the spec with the slice that builds P76. | S14a |
| P78 | **Workarounds for faults that Lyric 5.1.1 has fixed still stand** (S10k): lyric#612 (`checker.lyr`, the scopes in a class of their own), #747 (`embed.lyr`), #749 (`checker.lyr`, a comment beside its arm), #745 (`tests/scriptapi.lyr`), #667 (`bench/suite.lyrs`). They cost nothing a user sees. → 1.x, each with a test that the fault is gone. | S10k |
| P79 | **(measured, S15) The command line's start misses its bounds on Windows** (bench/README, Messpunkt 6; a quiet machine): a warm `hello` takes 18 ms of the 10 allowed, a cold one 54 to 55 ms of 50, where an empty C program takes 7 ms. The bounds held on Linux when they were last taken there (1.4 ms warm at S2, 30 ms cold at S7k); Linux is not measured again. What is embedded holds: the first instance from bytecode 2.7 to 3.0 ms of 5, an empty instance 10.9 KiB of 100, a call through the C ABI 4.5 to 5.3 µs of 5, so only just. Written down as it is, promised nowhere; what helps is in the start of the process and in the prelude's check (P21). | S10k |
| P80 | **(closed, S14a)** **A host cannot take what a script prints** (found while cutting S12b): `print` and `std.io`'s streams write to the process's standard streams, whichever program embeds the VM; one with a window, a log or a protocol on those streams has no way to them. An option of the load, `output`, in Lyric 5 and in C → **before 1.0**, with S14a. | S12 |
| P81 | **Lyric 5.1.1 builds a program for the CPU, the glibc and the macOS of the machine it is built on** (S13a): it names zig no target where the target is its own, not with `--target` either, so a binary given to others may stop at an instruction their CPU lacks. The archives go through `.github/zig-portable`, which names the target, and the CI checks the glibc and that no AVX register is used. Goes when Lyric 5 names it. Whoever builds from source for other machines needs the same. | S13 |
| P51 | **(closed, SC0f)** **The specification's base is older than the toolchain** (2026-12-10): `lyric-spec` branch `script` stands on `main` at `38ea610e`; Lyric 5.0 is the tag `v5.0.0`, 1358 lines added and 424 removed over 17 chapters since. One of the changes is `:: I & J` for a list of interfaces, where `:: [I, J]` now means one of them — Script still writes the list. Clocked to **SC0** (14): each changed rule is taken (the default, 00 Z3) or recorded as a deviation. **Decided (2026-12-15, the maintainer): Script follows `v5.0.0`**, but a list keeps `indexOf` (its `find` takes a predicate). Slices SC0a–SC0f in plan 14. | 2026-12-10 |
| P50 | **P24 is decided by 15 C6** (2026-12-10): a range stays an `Iterable`, and the adapters stand at it as at a list — `(0..n).map(f)` answers a list. S7c6c2's note that `xs.iter().map(f)` is the one way is replaced there. | 2026-12-10 |

## What 1.0 fixes (S14a, 2026-12-28, by recommendation)

Every open point was read for one question: would settling it after 1.0 break a program that ran?

**Before 1.0:** P76, P77 and P80 (closed with S14a), P79 (measured with S15: embedding holds, the start on Windows misses; no program breaks by it). The release build (P31, P46, P48, P58) and P71 closed with S10k.

**Fixed as it is**, since another answer later would break programs: P2, P3, P10 and P13 (how a line is read), P14 (an interface member that writes no
`throws` throws what its implementations throw), P17 (tasks, channels and time in the prelude), P24, P27, P30, P32, P35, P39, P40 (`os.envs()` is a list of
pairs), P68 (a constant of a generic type is one per type and read as `Grid.size`; `Grid<int>.size` could be added).

**1.x, since it only adds** (what is refused today becomes allowed, or a message or a time gets better): P5, P6, P7, P8, P15, P29, P37, P38, P41, P42, P43
(the attributes left), P44, P57, P59, P63, P64, P66, P67, P73, P74, P78, P81. P11 meets development builds only; P12 and P47 are internal; P1 is Lyric 5's; P16's form
is not promised.

**The promise.** A program that compiles without an error and runs under 1.0 does so under every 1.x, with the same result, except where it rests on a
fault that is fixed. A 1.x may add names to `std` and to the prelude (a script's own name hides the prelude's), members to `std`'s
types, variants to an enum marked `@NonExhaustive`, fields to the JSON output, options to the commands, warnings and hints. Not promised: the wording of messages (the codes
are), the form of a backtrace, the style `fmt` writes, the bytecode (a file of another version is refused and compiled again), the order in which tasks interleave,
fuel per operation. For a host: the API in Lyric 5 and the C ABI (`abiLevel`) keep what they have and only gain.
