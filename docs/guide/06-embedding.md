# Embedding

A program in Lyric 5 or in C loads a script into an **instance**, runs its top level once with `init`, and then
calls its functions. The script holds only the rights the host gives it, and each call may have a budget. The
code here comes from the example hosts in [`examples/hosts`](../../examples/hosts): a game with mods in
[Lyric 5](../../examples/hosts/lyric5/src/main.lyr) and in [C](../../examples/hosts/c/host.c), and a
[host that runs jobs](../../examples/hosts/jobs/src/main.lyr).

## Set up

A Lyric 5 package depends on `lyric_script`:

```toml
[package]
name = "my_host"
version = "0.1.0"
toolchain = "5.1.1"

[dependencies]
lyric_script = { git = "https://github.com/lyriclang/lyric-script.git", tag = "v1.0.0" }
```

A C program links `liblyric_script` and includes `lyric_script.h`. `lyric build --lib` in this repository makes
both; on Windows it is `lyric build --lib --shared`, a DLL with its import library. Start the runtime with
`lyr_init` first. What C holds of the VM is a number, which `lyrs_release` lets go, and every function answers a
status, `LYR_OK` or `LYR_ERROR` with the reason in `lyr_take_error`.

## Host modules

A host gives scripts its own functions as modules: declarations without a body, which a script imports as
`import host.<name>`. `@Requires` asks a right for one. In Lyric 5 a struct marked `@ScriptApi` is such a
module and its implementation at once:

```lyric from=examples/hosts/lyric5/src/main.lyr#module
@ScriptApi("game")
struct Game {
    /// Says `text` in the game's log.
    static fn say(text: string) {
        println(f"mod: {text}");
    }

    static fn score(): int {
        return world.score;
    }

    static fn add(points: int): int {
        world.score += points;
        return world.score;
    }

    static fn tally(words: string[]): Map<string, int> {
        let m = Map<string, int>.new();
        for (w in words) {
            m[w] = (m[w] ?? 0) + 1;
        }
        return m;
    }

    static fn ranks(scores: int[]): int[] {
        let out = [0] * scores.length();
        var k = 0;
        while (k < scores.length()) {
            out[k] = scores[k] / 10;
            k += 1;
        }
        return out;
    }

    @Requires("cheats")
    static fn setScore(n: int) {
        world.score = n;
    }

    static fn crash(): int throws GameError {
        throw GameError { };
    }
}
```

```lyric from=examples/hosts/lyric5/src/main.lyr#register
let vm = vmOf();
try! Game.register(vm);
```

In C the module is its text, and each function is a pointer:

```c from=examples/hosts/c/host.c#c-module
static const char *gameModule =
    "fn say(text: string)\n"
    "fn add(points: int): int\n"
    "fn score(): int\n"
    "@Requires(\"cheats\")\n"
    "fn setScore(n: int)\n";
```

```c from=examples/hosts/c/host.c#c-add
static int64_t add(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t points = 0;
    (void)userdata, (void)call, (void)count;
    lyrs_value_int(args[0], &points);
    score += points;
    return intValue(score);
}
```

```c from=examples/hosts/c/host.c#c-register
int64_t vm = 0, inst = 0, r = 0;
lyrs_vm_new(NULL, &vm);
if (lyrs_vm_host(vm, "game", gameModule) != LYR_OK) {
    printf("host.game: %s\n", failure());
    return 1;
}
lyrs_vm_implement(vm, "game", "say", say, NULL);
lyrs_vm_implement(vm, "game", "add", add, NULL);
lyrs_vm_implement(vm, "game", "score", getScore, NULL);
lyrs_vm_implement(vm, "game", "setScore", setScore, NULL);
lyrs_vm_host(vm, "events", eventsModule);
lyrs_vm_implement(vm, "events", "hold", hold, NULL);
lyrs_vm_implement(vm, "events", "ask", ask, NULL);
```

A module of the host may also declare handles (classes without fields, which stand for a number of the host's),
structs, errors and callbacks. Two handles are equal where their class and number are, in `==` and as a
`Map`'s key alike. Register all modules and implementations before the first load: a load seals the
VM.

## Load, `init`, call

`load` compiles the source and checks its rights. A script with an error, or one that asks for more than the
host gives, makes no instance; the host gets the diagnostics. One that loads tells what it is warned of,
`inst.warnings()` (in C `lyrs_instance_warnings`); a reload's report has those of the new version. The VM keeps
the last 16 modules it compiled, so that loading a source again costs no compile. A host gives rights with `allow` or `all`, in C
with `lyrs_options_allow` ([chapter 4](04-rights.md#an-editor-or-a-host)). Then `init` runs the top level, and `call` runs a
public function by name:

```lyric from=examples/hosts/lyric5/src/main.lyr#load
let inst = try! vm.load("mod.lyrs", mod);
try! inst.init(Budget { });
var n = 1;
while (n <= 3) {
    println(f"onTick({n}) = {call(inst, "onTick", [Value.Int(n)], Budget { fuel = 1000 })}");
    n += 1;
}
```

```c from=examples/hosts/c/host.c#c-load
if (lyrs_vm_load(vm, "mod.lyrs", mod, 0, &inst) != LYR_OK) {
    printf("the mod: %s\n", failure());
    return 1;
}
lyrs_instance_init(inst, unlimited, &r);
lyrs_release(r);
Budget tick = { 1000, -1, -1 };
for (int64_t n = 1; n <= 3; n++) {
    int64_t arg = intValue(n);
    char what[32];
    lyrs_instance_call(inst, "onTick", &arg, 1, tick, &r);
    snprintf(what, sizeof what, "onTick(%lld)", (long long)n);
    show(what, r);
    lyrs_release(arg);
}
```

Values cross as copies: `int`, `float`, `bool`, `char`, `string`, lists of them, and maps with `int`, `char`,
`bool` or `string` keys. The one reference a host holds into an instance is an object it holds, below. A call ends as a value, an error that
left the script, a panic, a halt for its budget (*suspended*), *aborted*, *stale* after a reload, or an exit.

```lyric from=examples/hosts/lyric5/src/main.lyr#results
// what a call gave, as the game shows it
fn shown(r: CallResult): string {
    return match (r) {
        .Ok(v) => f"{v:?}",
        .Panic(p) => f"panic {p.code}: {p.message}",
        .Suspended => "halted by its budget",
        .Aborted => "aborted",
        _ => "something else",
    };
}
```

After a panic the instance takes calls as before. A halted instance takes only a resume, `cancel` or `abort`;
one whose script ran `exit` takes none.

## Errors

An error that leaves the script is a result, not a failure of the host. It carries the type's name, the
message, the causes and the frames:

```lyric from=examples/hosts/jobs/src/main.lyr#errors
println(shown(try! inst.call("verify", [Value.Object(endless)], Budget { })));
```

A panic and an error carry their frames twice: `trace`, the lines of a report, and `frames`, each a function, a
file and a line, the innermost first. The entry's file is the name the script was loaded under; a file
of the standard library begins with `std/`, and no module of a script's or a package's does. Of more than 100
frames both keep the 50 innermost and the 50 outermost, and `omitted` says how many are left out.
`Instance.haltedFrames()` gives the frames of a halted call. In C they are `lyrs_result_frames`,
`lyrs_result_omitted` and `lyrs_instance_halted_frames`: a list whose frames are lists of function, file and line;
a later version may add parts after these three.

A host's own function can fail in two ways. An error it declares in `throws` is thrown in the script, which can
catch it. Anything else is a panic of the script. A function that panics itself, in Lyric 5, is a panic of the
script too (`LYS-RT0902`), and the instance takes calls after it; so is a panic of the `output` function.

## Budgets and halts

A budget is fuel (a unit for a backward jump or a call, the same every time), a deadline, and the bytes a call
may allocate, each optional. When one runs out, the whole instance halts where it stands. `resume` with a new
budget goes on, and `abort` ends the instance:

```lyric from=examples/hosts/lyric5/src/main.lyr#halt
println(f"spin() = {call(inst, "spin", [], Budget { fuel = 100000 })}");
println(f"abort: {shown(try! inst.abort())}");
```

```c from=examples/hosts/c/host.c#c-halt
Budget little = { 100000, -1, -1 };
lyrs_instance_call(inst, "spin", NULL, 0, little, &r);
show("spin()", r);
lyrs_instance_abort(inst, &r);
show("abort", r);
lyrs_release(inst);
```

`cancel` gives up a halted call and keeps the instance: its `defer`s run, and no `catch` takes the unwinding.

```lyric from=examples/hosts/jobs/src/main.lyr#cancel
// a job that used its budget: given up, what it cleans up runs, the instance stays
println(
    f"grind: {shown(try! inst.call("grind", [Value.Object(endless)], Budget { fuel = 1000 }))}"
);
println(f"at: {inst.haltedAt().length() > 0}");
println(f"cancel: {shown(try! inst.cancel(Budget { fuel = 1000 }))}");
println(shown(try! inst.call("history", [], Budget { })));
```

```c from=examples/hosts/c/host.c#c-cancel
Budget little = { 1000, -1, -1 };
lyrs_instance_call(inst, "patrol", NULL, 0, little, &r);
show("patrol()", r);
lyrs_instance_cancel(inst, unlimited, &r);
int64_t kind = -1;
lyrs_result_kind(r, &kind);
printf("cancel: %s\n", kind == 0 ? "given up" : "not given up");
lyrs_release(r);
```

`spent()` and `haltedBy()` (`lyrs_instance_spent_fuel`, `lyrs_instance_halted_by`) say what a call used and
what halted it.

A host that keeps one instance for what it loads and unloads together, with the parts as objects inside it, and a
budget for each step or call, keeps a loop in a script from holding up the rest.

## Started calls and waiting

`call` waits for what the script waits for: a timer, a program, a channel. A host that must not stall **starts**
a call instead, and **steps** it: each step runs what is ready and never waits. A loop over `step` therefore
needs its own pause, a sleep or a wait for the host's own event, or it spins. The same holds for a loop that
calls into the instance only so that its tasks go on.

A host function can also answer later: it **parks** the call, the script's task waits, and the host answers when
it knows.

```lyric from=examples/hosts/jobs/src/main.lyr#j-host
let vm = vmOf();
try! vm.host("desk", "fn ask(about: string): string\n");
try! vm.implement("desk", "ask", (caller, args) => {
    match (args[0]) {
        .Str(about) => desk.open.push((try! caller.park(), about)),
        _ => { }
    }
    Value.Void
});
```

```lyric from=examples/hosts/jobs/src/main.lyr#wait
// a job that waits for the host: started, answered, stepped to its end
match (try! inst.start("greet", [Value.Object(hello)], Budget { })) {
    .Waiting => println("greet waits for the desk"),
    .Done(r) => println(shown(r)),
}
while (desk.open.length() > 0) {
    let (wait, about) = desk.open.removeAt(0);
    try! inst.answer(wait, Value.Str(f"world, about {about}"));
}
match (try! inst.step()) {
    .Waiting => println("still waiting"),
    .Done(r) => println(f"greet: {shown(r)}"),
}
```

```c from=examples/hosts/c/host.c#c-ask
/* host.events.ask: the game does not know yet; it answers the wait later */
static int64_t question = 0;

static int64_t ask(void *userdata, int64_t call, int64_t *args, int64_t count) {
    (void)userdata, (void)args, (void)count;
    lyrs_call_park(call, &question);
    return 0;
}
```

```c from=examples/hosts/c/host.c#c-answer
lyrs_instance_start(inst, "greet", NULL, 0, unlimited, &done);
printf("greet(): %s\n", done == 0 ? "waiting" : "done");
lyrs_str((uint8_t *)"Ada", 3, &answer);
lyrs_instance_answer(inst, question, answer, &waited);
lyrs_release(answer);
lyrs_release(question);
lyrs_instance_step(inst, false, unlimited, &done);
lyrs_result_value(done, &v);
printf("greet() = %s\n", textOf(v, buf, sizeof buf));
lyrs_release(v);
lyrs_release(done);
```

An answer is checked where it is given. A value of another type than the function declares, or an error it
does not declare, is the host's mistake: `answer` and `fail` throw `InstanceMisuse` (`LYR_ERROR` in C), and
the call keeps waiting for another answer. A function that *returns* such a value at once is a panic of the
script.

A callback is a script function a host function was given. The host calls it while it runs, or keeps it and
calls it later.

```lyric from=examples/hosts/lyric5/src/main.lyr#events
try! vm.host("events", "fn hold(f: fn(int) -> int): void\n");
try! vm.implement("events", "hold", (caller, args) => {
    match (args[0]) {
        .Callback(cb) => {
            try! caller.keep(cb);
            events.kept = cb;
        }
        _ => { }
    }
    Value.Void
});
```

```c from=examples/hosts/c/host.c#c-hold
/* host.events.hold: the game keeps the callback the mod gives it */
static int64_t kept = 0;

static int64_t hold(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t v = 0;
    (void)userdata, (void)count;
    lyrs_call_keep(call, args[0], &kept);
    lyrs_void(&v);
    return v;
}
```

## Reload

A host replaces a running script with a new source. Variables of the same name and type keep their values, the
top level runs again, and objects of changed classes are rebuilt in place. A source that does not compile
changes nothing. Callbacks kept before a reload answer *stale* after it.

```lyric from=examples/hosts/lyric5/src/main.lyr#reload
// reloads the mod with `source`: the report of a reload that took place, or why none did
fn reloadMod(vm: Vm, inst: Instance, what: string, source: string): void {
    try {
        let r = vm.reload(inst, "reload.lyrs", source, Budget { });
        let state = if (r.applied) "applied" else "not applied";
        println(f"reload {what}: {state}\n{reportText(r.report)}");
    } catch (e: LoadError) {
        println(f"reload {what}: refused: {firstLine(e.message())}");
    } catch (e: InstanceMisuse) {
        println(f"reload {what}: the host's mistake: {e.message()}");
    } catch (e: MigrateError) {
        println(f"reload {what}: the hook of '{e.binding}' does not fit");
    }
}
```

```c from=examples/hosts/c/host.c#c-reload
/* reloads the mod with `source`: the report of a reload that took place, or why none did */
static void reloadMod(int64_t inst, const char *what, const char *source) {
    int64_t reload = 0, n = 0;
    bool applied = false;
    char buf[512];
    if (lyrs_instance_reload(inst, "reload.lyrs", source, unlimited, &reload) != LYR_OK) {
        char *line = (char *)failure();
        char *end = strchr(line, '\n');
        if (end != NULL) {
            *end = 0;
        }
        printf("reload %s: refused: %s\n", what, line);
        return;
    }
    lyrs_reload_applied(reload, &applied);
    lyrs_reload_report(reload, (uint8_t *)buf, sizeof buf - 1, &n);
    buf[n] = 0;
    printf("reload %s: %s\n%s\n", what, applied ? "applied" : "not applied", buf);
    lyrs_release(reload);
}
```

The instance must be at rest. `@Migrate` on a function carries a `var` whose type changes; the
[rules](https://github.com/lyriclang/lyric-spec/blob/script/spec/17-host.md) say what is carried.

The report names what did not carry over: `report.lost` has each `var`, and each field as `Type.field`, with
the reason — `its type changed from 'int' to 'string'`, `it is gone`, `it is new` —, and the text has a line
`lost: name: reason` for each. One change of type keeps the value: an `int` that is a `float` now is converted,
for a `var` and for a field, and named in `report.converted`.

## Held objects

A host can make an object of a public class of the script, keep it, read and write its `pub` fields, pass it to
functions, and keep it across a reload:

```lyric from=examples/hosts/jobs/src/main.lyr#j-reload
// a new version of the script: the objects the host holds come along
let reloaded = try! vm.reload(inst, "jobs.lyrs", second, Budget { });
println(f"reload applied: {reloaded.applied}");
report(inst, hello);
report(inst, endless);
try! inst.releaseObject(hello);
try! inst.releaseObject(endless);
```

```c from=examples/hosts/c/host.c#c-objects
const char *names[1] = { "name" };
int64_t name = 0;
lyrs_str((uint8_t *)"north", 5, &name);
lyrs_instance_create(inst, "Door", names, &name, 1, unlimited, &r);
lyrs_result_value(r, &door);
lyrs_release(name);
lyrs_release(r);
lyrs_instance_call(inst, "knock", &door, 1, unlimited, &r);
lyrs_release(r);
showField(inst, door, "knocks");
lyrs_instance_reload(inst, "keeper.lyrs", keeper2, unlimited, &reload);
lyrs_release(reload);
lyrs_instance_call(inst, "knock", &door, 1, unlimited, &r);
lyrs_release(r);
showField(inst, door, "name");
showField(inst, door, "knocks");
showField(inst, door, "color");
lyrs_instance_release_object(inst, door);
lyrs_release(door);
```

## Taking the output

By default `print` and `println` write to the process's streams. A load can give them to a function of the host
instead; a program the script starts still writes to the process's streams.

```lyric from=examples/hosts/jobs/src/main.lyr#output
// what a job prints comes here, not to the process's streams
var inst = try! vm.load(
    "jobs.lyrs",
    first,
    output: (_: OutputStream, bytes: uint8[]) => print(f"script: {string.fromUtf8Lossy(bytes)}")
);
try! inst.init(Budget { });
```

```c from=examples/hosts/c/host.c#c-output
/* what the mod prints comes here, stream 1 the output and 2 the errors */
static void scriptOut(void *userdata, int64_t stream, uint8_t *bytes, int64_t count) {
    (void)userdata, (void)stream;
    printf("script: %.*s", (int)count, (const char *)bytes);
}
```

```c from=examples/hosts/c/host.c#c-options
lyrs_options_new(&options);
lyrs_options_seed(options, 7);
lyrs_options_output(options, scriptOut, NULL);
if (lyrs_vm_load(vm, "keeper.lyrs", keeper1, options, &inst) != LYR_OK) {
    printf("the keeper mod: %s\n", failure());
    return;
}
lyrs_release(options);
```

## Debugging

A host of Lyric 5 loads a script for debugging with `debug: true` and then has `inst.debugger()`. `breakAt`
sets breakpoints. A stop halts the call as a budget does, and `resume(budget, how)` goes on: `Go.On` to the
next breakpoint, or `Into`, `Over` or `Out` of a function. The host reads where the script stands and what it
holds, without running code of the script:

```lyric from=examples/hosts/jobs/src/main.lyr#debug
// a script the host debugs: the line of each statement matters below
let sum: string = """
pub fn total(): int {
    let prices = [4, 5]
    var sum = 0
    for (price in prices) {
        sum += price
    }
    return sum
}
""";

// loaded for debugging, a script can stop before each statement
fn debugScene(vm: Vm): void {
    let inst = try! vm.load("sum.lyrs", sum, debug: true);
    try! inst.init(Budget { });
    let debugger = try! inst.debugger();
    println(f"breakpoint at line {debugger.breakAt("sum.lyrs", [3])[0]}");

    // a stop halts the call, as a budget does
    try! inst.call("total", [], Budget { });
    look(debugger);
    try! debugger.resume(Budget { }, Go.Over);
    look(debugger);
    println(f"total: {shown(try! debugger.resume(Budget { }, Go.On))}");
}

// where the script stands, and what it holds there
fn look(debugger: Debugger): void {
    let at = debugger.stopped()!;
    println(f"{at.reason:?} at {at.file}:{at.line}");
    let frames = try! debugger.frames();
    for (frame in frames) {
        println(f"  in {frame.function}, {frame.file}:{frame.line}");
    }
    let locals = try! debugger.variables(0);
    for (v in locals) {
        println(f"  {v.name}: {v.type} = {v.text}");
        if (v.ref != 0) {
            let parts = try! debugger.children(v.ref);
            for (part in parts) {
                println(f"    {part.name} = {part.text}");
            }
        }
    }
}
```

`pause()` stops a running script at its next statement, and `globals()` reads the top level's bindings. A
script loaded without `debug` pays nothing. The C API does not debug. The
[rules](https://github.com/lyriclang/lyric-spec/blob/script/spec/13-embedding.md) are rule 17. An editor
debugs a script with [`lyric-script dap`](07-debugging.md).

## Threads

An instance takes **one entry at a time**: `init`, a call, a step, a resume, a callback, `abort`. A second one
while it runs, from another thread or from a function of the host within the call, is the host's mistake. An
instance moves to another thread only while it **rests**: nothing runs, and no program or signal of its script
is waited for. Instances of one VM run on threads of their own at the same time. `pause()` is the one method
that may be called from another thread while an instance runs.

Next: [debugging](07-debugging.md). Back: [programs](05-programs.md).
