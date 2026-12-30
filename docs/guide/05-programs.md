# Programs

## Modules

A file is a module, and a program is the script you start and the modules its imports reach. `import shapes`
names `shapes.lyrs` beside the script, `import a.b` the file `a/b.lyrs`, with the case exactly as written.

```lyrs file=shapes.lyrs module
struct Square {
    side: int
    fn area(): int = this.side * this.side
}

private fn secret(): int = 42
```

```lyrs file=main.lyrs
import shapes { Square }

println(Square { side = 4 }.area())
```

```console
$ lyric-script main.lyrs
16
```

A declaration is seen by other modules unless it is `private`. Only the script you start runs its statements:
an imported module's `let` and `var` are filled before it runs.

## A project

A project is a folder with a `lyric-script.toml` and its program in `src/`. Without a file, `run` and `check`
take `src/main.lyrs`.

```toml file=geo/lyric-script.toml
[package]
name = "geo"
version = "1.0.0"
```

```lyrs file=geo/src/lib.lyrs module
fn area(w: int, h: int): int = w * h
```

```toml file=app/lyric-script.toml
[package]
name = "app"
version = "0.1.0"

[dependencies]
geo = { path = "../geo" }
```

```lyrs file=app/src/rooms.lyrs module
import geo { area }

fn floor(): int = area(4, 5) + area(2, 3)
```

```lyrs file=app/src/main.lyrs
import app.rooms { floor }

println(f"{floor()} square meters")
```

```console cwd=app
$ lyric-script run
26 square meters
```

Inside a project, a module is named with the package's name, `app.rooms`, or with `self.rooms`.

## Dependencies

`[dependencies]` names what the package imports: a folder, as above, or a git repository by `tag`, `branch` or
`rev`:

```toml file=other/lyric-script.toml
[package]
name = "other"
version = "0.1.0"

[dependencies]
toolkit = { git = "https://example.org/toolkit.git", tag = "v1.2.0" }
```

`lyric-script` writes the commit and a hash of each git dependency into `lyric-script.lock`, which you check in
with the manifest. A locked branch stays at its commit until `lyric-script update` moves it. `--locked` refuses
a lock that does not fit, `--offline` fetches nothing. There is no registry.

A single script has no manifest: it declares dependencies in its frontmatter, and `lyric-script lock FILE` writes
a lock beside it.

```lyrs file=tool.lyrs
---
[dependencies]
geo = { path = "geo" }
---
import geo { area }

println(area(7, 6))
```

```console
$ lyric-script tool.lyrs
42
```

## Tests

A test is a function of the top level with `@Test`. The tests of a package are in its `src/` and `tests/`, and
`lyric-script test` runs them; a file or a folder can be named. A file below `tests/` imports the package by name.

```lyrs file=app/tests/rooms.lyrs module
import std.test { Test, assertEq }
import app.rooms { floor }

@Test
fn floorAddsTheRooms() {
    assertEq(floor(), 26)
}

@Test { skip = "no kitchen yet" }
fn kitchen() {
}
```

```console cwd=app
$ lyric-script test
ok    tests.rooms.floorAddsTheRooms
skip  tests.rooms.kitchen: no kitchen yet

2 tests: 1 passed, 0 failed, 1 skipped
```

`--filter TEXT` takes the tests whose name holds the text, `--json` writes a line of JSON for each, and `--allow`
gives rights as for `run`. A test fails on a panic, an error that leaves it, or when its time, 60 seconds unless
`@Test { timeout = … }` says otherwise, runs out.

## One style

`lyric-script fmt` puts sources in one form; it has no options of style. `--check` names the files that differ,
`--diff` shows the changes, and neither writes.

```text file=messy.lyrs
fn add(a:int,b:int):int{return a+b}
println(add(1,2))
```

```console
$ lyric-script fmt --diff messy.lyrs
--- messy.lyrs
+++ messy.lyrs
@@ -1,2 +1,2 @@
-fn add(a:int,b:int):int{return a+b}
-println(add(1,2))
+fn add(a: int, b: int): int { return a + b }
+println(add(1, 2))
```

## What a diagnostic means

Every diagnostic has a code, and `explain` says more about it:

```console
$ lyric-script explain SEM0001
LYS-SEM0001: a value of another type than the place takes
area: 03-types

An `int` widens where a `float` is taken; nothing else changes its type on its own. Lyric 5's
LYR-SEM0001.
```

## Tasks and channels

`spawn` starts a task, which runs when another waits. `await` waits for a task's value, and a `Channel` hands
values from one task to another. Tasks run one at a time, cooperatively: a loop that never waits lets no other
task run.

```lyrs
let results = Channel<int>.new()
let workers = [1, 2, 3].map { n => spawn { results.send(n * n) } }
var sum = 0
for (_ in workers) {
    sum += results.recv()!
}
println(sum)
let slow = spawn {
    sleep(Duration.ofMillis(10))
    "done"
}
println(slow.await())
```

```output
14
done
```

A `Select` waits on several channels, `TaskScope` keeps tasks within a block, and `withTimeout` gives up a
block that takes too long. The [specification](https://github.com/lyriclang/lyric-spec/blob/script/spec/10-concurrency.md)
has them all.

## Reload

A running script can be given a new version, and keeps its state. A `var` with the same name and type keeps its
value; the statements of the new version run again. `run --reload` shows it: the first version runs, then each
`--reload` file replaces it in turn.

```lyrs file=counter.lyrs
var count = 0
count += 1
println(f"count is {count}")
```

```text file=counter2.lyrs
var count = 0
count += 10
println(f"count is now {count}")
```

```console
$ lyric-script run --reload counter2.lyrs counter.lyrs
count is 1
count is now 11
reload counter2.lyrs: applied
carried: count
```

`run --watch script.lyrs` keeps running and reloads whenever a file of the program changes. A version that does
not compile is shown and leaves the running one as it is. A change while the top level is still running restarts
the program instead. A `var` whose type changes needs a `@Migrate` hook to carry it over, but for
an `int` that becomes a `float`, which keeps its number. The report says what was lost, and why. The
[rules of reload](https://github.com/lyriclang/lyric-spec/blob/script/spec/17-host.md) are the same for a host
(see [embedding](06-embedding.md#reload)).

Next: [embedding](06-embedding.md). Back: [rights](04-rights.md).
