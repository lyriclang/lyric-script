/* The C ABI of Lyric-Script against its static library (S8h1; spec 13 rule 11): a host of C's
 * makes a VM, loads a script, calls it with values and reads what comes back; its mistakes come
 * back as statuses. Built and run by the CI on every target:
 *   lyric5 build --lib
 *   zig cc tests/c/abi.c -I out/debug/<target> out/debug/<target>/liblyric_script.a <libs> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lyric_script.h"

static int checks = 0;
static int failed = 0;

static void check(int ok, const char *what) {
    checks++;
    if (!ok) {
        failed++;
        printf("FAIL %s\n", what);
    }
}

/* the message of the error the last export left, as text */
static char said[512];
static const char *taken(void) {
    LyrError e;
    said[0] = 0;
    /* it answers the failed export's status; LYR_OK where nothing failed */
    if (lyr_take_error(&e) != LYR_OK && e.message != NULL) {
        snprintf(said, sizeof said, "%s", e.message);
    }
    return said;
}

static int64_t ok(LyrStatus s, int64_t n, const char *what) {
    if (s != LYR_OK) {
        printf("FAIL %s: status %d: %s\n", what, (int)s, taken());
        failed++;
    }
    checks++;
    return n;
}

static const char *text(int64_t v) {
    static char buf[256];
    int64_t n = 0;
    if (lyrs_value_text(v, (uint8_t *)buf, sizeof buf - 1, &n) != LYR_OK) {
        return taken();
    }
    buf[n < (int64_t)sizeof buf - 1 ? n : (int64_t)sizeof buf - 1] = 0;
    return buf;
}

static const char *message(int64_t r) {
    static char buf[256];
    int64_t n = 0;
    if (lyrs_result_message(r, (uint8_t *)buf, sizeof buf - 1, &n) != LYR_OK) {
        return taken();
    }
    buf[n < (int64_t)sizeof buf - 1 ? n : (int64_t)sizeof buf - 1] = 0;
    return buf;
}

static const char *source =
    "var calls = 0\n"
    "pub fn add(a: int, b: int): int = a + b\n"
    "pub fn greet(name: string): string = \"hi \" + name\n"
    "pub fn total(xs: int[]): int {\n"
    "    var t = 0\n"
    "    for (x in xs) {\n"
    "        t += x\n"
    "    }\n"
    "    return t\n"
    "}\n"
    "pub fn count(m: Map<string, int>): Map<string, int> {\n"
    "    m[\"n\"] = m.length()\n"
    "    return m\n"
    "}\n"
    "pub fn half(x: float): float = x / 2.0\n"
    "pub fn next(c: char): char = (c as int + 1) as char\n"
    "pub fn boom(): int = [1][3]\n"
    "pub fn spin(): int {\n"
    "    var i = 0\n"
    "    while (i < 100000) {\n"
    "        i += 1\n"
    "    }\n"
    "    return i\n"
    "}\n"
    "pub fn nap(): int {\n"
    "    sleep(Duration.ofMillis(5))\n"
    "    return 7\n"
    "}\n";

/* functions of the host's in C (S8h2) */

static const char *ioSource =
    "struct Bad :: [Error] {\n"
    "    code: int\n"
    "    fn message(): string\n"
    "}\n"
    "class Box {\n"
    "    fn size(): int\n"
    "}\n"
    "fn twice(n: int): int\n"
    "fn refuse(): int\n"
    "fn bad(n: int): int throws Bad\n"
    "fn sum(xs: int[], f: fn(int) -> int): int\n"
    "fn hold(f: fn() -> int): void\n"
    "fn box(): Box\n";

static const char *ioScript =
    "import host.io { Bad, bad, box, hold, refuse, sum, twice }\n"
    "pub fn a(): int = twice(21)\n"
    "pub fn b(): int = refuse()\n"
    "pub fn c(): string {\n"
    "    try {\n"
    "        bad(1)\n"
    "        return \"none\"\n"
    "    } catch (e: Bad) {\n"
    "        return f\"{e.code} {e.message()}\"\n"
    "    }\n"
    "}\n"
    "pub fn d(): int = sum([1, 2, 3], (x: int) => x * x)\n"
    "fn seven(): int = 7\n"
    "pub fn e() {\n"
    "    hold(seven)\n"
    "}\n"
    "pub fn f(): int = box().size()\n";

static int64_t keptCallback = 0;

static int64_t intValue(int64_t n) {
    int64_t v = 0;
    lyrs_int(n, &v);
    return v;
}

static int64_t twice(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t x = 0;
    (void)call;
    (*(int *)userdata)++;
    if (count != 1 || lyrs_value_int(args[0], &x) != LYR_OK) {
        return 0;
    }
    return intValue(x * 2);
}

static int64_t refuse(void *userdata, int64_t call, int64_t *args, int64_t count) {
    (void)userdata, (void)args, (void)count;
    lyrs_call_fail(call, "the host says no");
    return 0;
}

static int64_t bad(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t code = intValue(7), error = 0;
    (void)userdata, (void)args, (void)count;
    lyrs_struct("io.Bad", &code, 1, &error);
    lyrs_call_throw(call, error);
    lyrs_release(error);
    lyrs_release(code);
    return 0;
}

static int64_t badMessage(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t s = 0;
    (void)userdata, (void)call, (void)args, (void)count;
    lyrs_str((uint8_t *)"went bad", 8, &s);
    return s;
}

/* calls the callback for every element and adds what it answers */
static int64_t sum(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t n = 0, total = 0;
    (void)userdata, (void)count;
    lyrs_value_length(args[0], &n);
    for (int64_t k = 0; k < n; k++) {
        int64_t item = 0, r = 0, v = 0, x = 0;
        lyrs_value_item(args[0], k, &item);
        if (lyrs_call_invoke(call, args[1], &item, 1, &r) != LYR_OK || lyrs_result_value(r, &v) != LYR_OK) {
            lyrs_call_fail(call, "the callback gave nothing");
            return 0;
        }
        lyrs_value_int(v, &x);
        total += x;
        lyrs_release(item);
        lyrs_release(r);
        lyrs_release(v);
    }
    return intValue(total);
}

static int64_t hold(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t v = 0;
    (void)userdata, (void)count;
    lyrs_call_keep(call, args[0], &keptCallback);
    lyrs_void(&v);
    return v;
}

static int64_t box(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t h = 0;
    (void)userdata, (void)call, (void)args, (void)count;
    lyrs_handle("io.Box", 4, &h);
    return h;
}

static int64_t boxSize(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t id = 0;
    (void)userdata, (void)call, (void)count;
    lyrs_value_handle(args[0], &id);
    return intValue(id * 10);
}

static int64_t callFor(int64_t inst, const char *name) {
    lyric_script_abi_Budget none = { -1, -1, -1 };
    int64_t r = 0;
    ok(lyrs_instance_call(inst, name, NULL, 0, none, &r), 0, name);
    return r;
}

static void host(void) {
    lyric_script_abi_Budget none = { -1, -1, -1 };
    int calls = 0;
    int64_t vm = 0, inst = 0, r = 0, v = 0, n = 0, kind = -1;
    ok(lyrs_vm_new(NULL, &vm), 0, "a VM for the host");
    ok(lyrs_vm_host(vm, "io", ioSource), 0, "host.io");
    ok(lyrs_vm_implement(vm, "io", "twice", twice, &calls), 0, "twice");
    ok(lyrs_vm_implement(vm, "io", "refuse", refuse, NULL), 0, "refuse");
    ok(lyrs_vm_implement(vm, "io", "bad", bad, NULL), 0, "bad");
    ok(lyrs_vm_implement(vm, "io", "Bad.message", badMessage, NULL), 0, "Bad.message");
    ok(lyrs_vm_implement(vm, "io", "sum", sum, NULL), 0, "sum");
    ok(lyrs_vm_implement(vm, "io", "hold", hold, NULL), 0, "hold");
    ok(lyrs_vm_implement(vm, "io", "box", box, NULL), 0, "box");
    ok(lyrs_vm_implement(vm, "io", "Box.size", boxSize, NULL), 0, "Box.size");
    check(lyrs_vm_implement(vm, "io", "nothing", twice, NULL) == LYR_ERROR, "a function not declared");
    check(strstr(taken(), "declares no function 'nothing'") != NULL, "said so");

    /* through bytecode: compiled, copied out, loaded as the host's own */
    int64_t code = 0, length = 0;
    ok(lyrs_vm_compile(vm, "io.lyrs", ioScript, &code), 0, "compile");
    ok(lyrs_bytes(code, NULL, 0, &length), 0, "measure the bytecode");
    check(length > 0, "bytecode");
    uint8_t *bytes = (uint8_t *)malloc((size_t)length);
    lyrs_bytes(code, bytes, length, &length);
    ok(lyrs_vm_load_trusted(vm, bytes, length, 0, &inst), 0, "load the bytecode");
    free(bytes);
    lyrs_release(code);
    ok(lyrs_instance_init(inst, none, &r), 0, "init");

    r = callFor(inst, "a");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 42 && calls == 1, "twice(21), the userdata counted");

    r = callFor(inst, "b");
    lyrs_result_kind(r, &kind);
    check(kind == 2, "a failed function is a panic");
    check(strstr(message(r), "the host says no") != NULL, "with the host's reason");

    r = callFor(inst, "c");
    lyrs_result_value(r, &v);
    check(strcmp(text(v), "7 went bad") == 0, "the host's error caught");

    r = callFor(inst, "d");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 14, "1 + 4 + 9 through the callback");

    r = callFor(inst, "e");
    check(keptCallback != 0, "a kept callback");
    ok(lyrs_instance_invoke(inst, keptCallback, NULL, 0, none, &r), 0, "invoke");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 7, "the kept callback's value");
    ok(lyrs_instance_release(inst, keptCallback), 0, "release the callback");
    check(lyrs_instance_invoke(inst, keptCallback, NULL, 0, none, &r) == LYR_ERROR, "no call after");

    r = callFor(inst, "f");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 40, "a handle's method");

    /* the VM is sealed by its first load */
    check(lyrs_vm_host(vm, "late", "fn f(): int\n") == LYR_ERROR, "a module after the load");
    check(strstr(taken(), "loaded a script already") != NULL, "said so");
    ok(lyrs_set_heap_limit(0), 0, "no heap limit");
    lyrs_release(inst);
    lyrs_release(vm);
}

/* a reload (S9f1): the instance goes on with a new version of its script */

static const char *reportOf(int64_t reload) {
    static char buf[256];
    int64_t n = 0;
    if (lyrs_reload_report(reload, (uint8_t *)buf, sizeof buf - 1, &n) != LYR_OK) {
        return taken();
    }
    buf[n < (int64_t)sizeof buf - 1 ? n : (int64_t)sizeof buf - 1] = 0;
    return buf;
}

/* the int a value number holds */
static int64_t intOf(int64_t v) {
    int64_t n = 0;
    lyrs_value_int(v, &n);
    return n;
}

static int64_t bumped(int64_t inst) {
    int64_t r = callFor(inst, "bump"), v = 0;
    lyrs_result_value(r, &v);
    return intOf(v);
}

static const char *counterV1 =
    "import host.io { hold }\n"
    "var counter = 0\n"
    "let label = \"one\"\n"
    "fn seven(): int = 7\n"
    "pub fn keep() {\n"
    "    hold(seven)\n"
    "}\n"
    "pub fn bump(): int {\n"
    "    counter += 1\n"
    "    return counter\n"
    "}\n"
    "pub fn name(): string = label\n";

static const char *counterV2 =
    "import host.io { hold }\n"
    "var counter = 0\n"
    "let label = \"two\"\n"
    "fn seven(): int = 8\n"
    "pub fn keep() {\n"
    "    hold(seven)\n"
    "}\n"
    "pub fn bump(): int {\n"
    "    counter += 10\n"
    "    return counter\n"
    "}\n"
    "pub fn name(): string = label\n";

static void reloading(void) {
    lyric_script_abi_Budget none = { -1, -1, -1 };
    int64_t vm = 0, inst = 0, r = 0, v = 0, n = 0, kind = -1, reload = 0;
    bool applied = false;
    ok(lyrs_vm_new(NULL, &vm), 0, "a VM for the reload");
    ok(lyrs_vm_host(vm, "io", "fn hold(f: fn() -> int): void\n"), 0, "host.io for the reload");
    ok(lyrs_vm_implement(vm, "io", "hold", hold, NULL), 0, "hold for the reload");
    ok(lyrs_vm_load(vm, "counter.lyrs", counterV1, 0, &inst), 0, "load v1");
    ok(lyrs_instance_init(inst, none, &r), 0, "init v1");
    check(bumped(inst) == 1 && bumped(inst) == 2, "the counter counts");
    callFor(inst, "keep");
    check(keptCallback != 0, "a callback kept before the reload");
    ok(lyrs_instance_invoke(inst, keptCallback, NULL, 0, none, &r), 0, "invoke before");
    lyrs_result_value(r, &v);
    check(intOf(v) == 7, "the callback of v1 answers");

    /* a source with an error is a status, and the instance is untouched */
    check(lyrs_instance_reload(inst, "bad.lyrs", "pub fn f(): int = \"no\"\n", none, &reload) == LYR_ERROR,
          "a reload of a bad source");
    check(strstr(taken(), "bad.lyrs:1:") != NULL, "its message names the place");
    check(bumped(inst) == 3, "the instance runs on after a reload that did not compile");

    /* a right the instance was not given is a status too */
    check(lyrs_instance_reload(inst, "fs.lyrs", "import std.fs { exists }\npub fn bump(): int = 1\n", none, &reload) == LYR_ERROR,
          "a reload that needs a right");
    check(strstr(taken(), "rights") != NULL, "said so");
    check(bumped(inst) == 4, "and the instance runs on after it");

    /* the counter survives, the let is computed again, the report names what was carried */
    ok(lyrs_instance_reload(inst, "counter.lyrs", counterV2, none, &reload), 0, "reload v2");
    ok(lyrs_reload_applied(reload, &applied), 0, "applied?");
    check(applied, "the new version is in place");
    check(strstr(reportOf(reload), "carried: counter") != NULL, "the report names the carried binding");
    check(strstr(reportOf(reload), "recomputed: label") != NULL, "and the one computed again");
    int64_t abandoned = -1;
    ok(lyrs_reload_abandoned(reload, &abandoned), 0, "abandoned");
    check(abandoned == 0, "no task was left standing");
    int64_t ended = 0;
    ok(lyrs_reload_result(reload, &ended), 0, "the new top level's result");
    lyrs_result_kind(ended, &kind);
    check(kind == 0, "the new top level ended with a value");
    check(bumped(inst) == 14, "the counter went on, with v2's step");
    r = callFor(inst, "name");
    lyrs_result_value(r, &v);
    check(strcmp(text(v), "two") == 0, "the let is v2's");

    /* the callback kept before the reload is stale after it */
    ok(lyrs_instance_invoke(inst, keptCallback, NULL, 0, none, &r), 0, "invoke after the reload");
    lyrs_result_kind(r, &kind);
    check(kind == 5, "a callback of the old version is stale");
    callFor(inst, "keep");
    ok(lyrs_instance_invoke(inst, keptCallback, NULL, 0, none, &r), 0, "invoke the new callback");
    lyrs_result_value(r, &v);
    check(intOf(v) == 8, "a callback kept by v2 answers");

    /* the budget of a reload halts the new top level, the instance goes on with resume */
    ok(lyrs_instance_reload(inst, "counter.lyrs",
                            "var counter = 0\nvar i = 0\nwhile (i < 100000) {\n    i += 1\n}\npub fn bump(): int = counter\n",
                            (lyric_script_abi_Budget){ 100, -1, -1 }, &reload), 0, "reload under a budget");
    lyrs_reload_result(reload, &ended);
    lyrs_result_kind(ended, &kind);
    check(kind == 3, "the new top level is halted");
    int64_t phase = -1;
    lyrs_instance_phase(inst, &phase);
    check(phase == 4, "suspended on the new version");
    /* a reload of a halted instance is the host's mistake, the instance untouched */
    check(lyrs_instance_reload(inst, "counter.lyrs", "var counter = 0\n", none, &reload) == LYR_ERROR,
          "a reload of a halted instance");
    check(strstr(taken(), "reload on an instance that is suspended") != NULL, "said so");
    ok(lyrs_instance_resume(inst, none, &r), 0, "resume the new top level");
    lyrs_result_kind(r, &kind);
    check(kind == 0, "it ends");
    ok(lyrs_instance_reload(inst, "counter.lyrs", "var counter = 0\n", none, &reload), 0, "a reload of a ready instance");

    /* a misuse: a number that is no instance */
    check(lyrs_instance_reload(vm, "x.lyrs", "var x = 0\n", none, &reload) == LYR_ERROR, "a VM as an instance");
    check(strstr(taken(), "is no instance") != NULL, "said so");
    check(lyrs_reload_applied(inst, &applied) == LYR_ERROR, "an instance as a reload");
    check(strstr(taken(), "is no reload") != NULL, "said so");
    lyrs_release(inst);

    /* a `defer` of a cancelled task that ends the instance: the new version is not applied */
    int64_t quit = 0;
    ok(lyrs_vm_load(vm, "quit.lyrs",
                    "let ch = Channel<int>.new(1)\nspawnDetached {\n    defer {\n        exit(4)\n    }\n    ch.recv()\n}\nyieldNow()\npub fn f(): int = 1\n",
                    0, &quit), 0, "load a script whose task exits in its defer");
    ok(lyrs_instance_init(quit, none, &r), 0, "init it");
    ok(lyrs_instance_reload(quit, "quit.lyrs", "pub fn f(): int = 2\n", none, &reload), 0, "reload it");
    ok(lyrs_reload_applied(reload, &applied), 0, "applied?");
    check(!applied, "the new version is not in place");
    lyrs_reload_result(reload, &ended);
    lyrs_result_kind(ended, &kind);
    check(kind == 6, "the exit of the defer is the result");
    check(strcmp(reportOf(reload), "") == 0, "and the report has nothing in it");
    lyrs_release(quit);
    lyrs_release(vm);
}

/* a load's options (rule 11): one number for any number of loads */

static const char *fsScript =
    "import std.fs { exists }\n"
    "pub fn here(): bool = exists(\".\")\n";

static const char *enterScript =
    "import std.term { TermSession }\n"
    "pub fn enter(): string {\n"
    "    try {\n"
    "        using let term = TermSession.enter()\n"
    "        return \"entered\"\n"
    "    } catch (e: IoError) {\n"
    "        return e.message()\n"
    "    }\n"
    "}\n";

/* what `enter()` says in an instance loaded under `options` */
static void entering(int64_t vm, int64_t options, char *out, size_t size) {
    lyric_script_abi_Budget none = { -1, -1, -1 };
    int64_t inst = 0, r = 0, v = 0;
    ok(lyrs_vm_load(vm, "enter.lyrs", enterScript, options, &inst), 0, "load the terminal script");
    ok(lyrs_instance_init(inst, none, &r), 0, "init it");
    r = callFor(inst, "enter");
    ok(lyrs_result_value(r, &v), 0, "what enter gave");
    snprintf(out, size, "%s", text(v));
    ok(lyrs_release(inst), 0, "release it, which closes it");
}

static void options(void) {
    int64_t vm = 0, o = 0, inst = 0, other = 0, code = 0, length = 0;
    char said1[256], said2[256];
    ok(lyrs_vm_new(NULL, &vm), 0, "a VM for the options");
    ok(lyrs_options_new(&o), 0, "options");
    check(o != 0, "a number");

    check(lyrs_vm_load(vm, "fs.lyrs", fsScript, 0, &inst) == LYR_ERROR, "no options give no right");
    check(strstr(taken(), "rights it was not given: file") != NULL, "said so");
    check(lyrs_vm_load(vm, "fs.lyrs", fsScript, o, &inst) == LYR_ERROR, "empty options give none");
    ok(lyrs_options_allow(o, "clock"), 0, "one right");
    ok(lyrs_options_allow(o, "file=."), 0, "another, with a scope");
    ok(lyrs_vm_load(vm, "fs.lyrs", fsScript, o, &inst), 0, "load with the right");
    /* set after the load: later loads only, and the number serves them */
    ok(lyrs_options_allow(o, "net=[nothing"), 0, "a scope that is none");
    check(lyrs_vm_load(vm, "fs.lyrs", fsScript, o, &other) == LYR_ERROR, "told by the load");
    check(strstr(taken(), "is no scope of net") != NULL, "said so");
    ok(lyrs_release(o), 0, "release the options");
    check(lyrs_vm_load(vm, "fs.lyrs", fsScript, o, &other) == LYR_ERROR, "released options");
    check(lyrs_options_seed(o, 1) == LYR_ERROR, "no setter on released options");
    check(lyrs_vm_load(vm, "fs.lyrs", fsScript, vm, &other) == LYR_ERROR, "a VM as options");
    check(strstr(taken(), "is no options") != NULL, "said so");
    check(lyrs_options_allow(vm, "file") == LYR_ERROR, "a right for a VM");
    check(lyrs_options_allow_all(0) == LYR_ERROR, "a right for none");
    check(lyrs_options_terminal(inst) == LYR_ERROR, "a terminal for an instance");
    ok(lyrs_release(inst), 0, "release the instance");

    /* every right, and bytecode under the same options */
    ok(lyrs_options_new(&o), 0, "options again");
    ok(lyrs_vm_compile(vm, "fs.lyrs", fsScript, &code), 0, "compile");
    lyrs_bytes(code, NULL, 0, &length);
    uint8_t *bytes = (uint8_t *)malloc((size_t)length);
    lyrs_bytes(code, bytes, length, &length);
    check(lyrs_vm_load_trusted(vm, bytes, length, o, &inst) == LYR_ERROR, "bytecode without the right");
    ok(lyrs_options_allow_all(o), 0, "every right");
    ok(lyrs_vm_load_trusted(vm, bytes, length, o, &inst), 0, "bytecode with every right");
    check(lyrs_vm_load_trusted(vm, bytes, length, vm, &other) == LYR_ERROR, "a VM as options of bytecode");
    free(bytes);
    lyrs_release(code);
    lyrs_release(inst);
    lyrs_release(o);

    /* the terminal is the host's to give; a CI's standard input is none */
    ok(lyrs_options_new(&o), 0, "options for the terminal");
    entering(vm, o, said1, sizeof said1);
    check(strstr(said1, "the host has not given the terminal") != NULL, "no terminal unasked");
    ok(lyrs_options_terminal(o), 0, "the terminal");
    entering(vm, o, said2, sizeof said2);
    check(strstr(said2, "has not given") == NULL, "given to a later load");
    lyrs_release(o);
    lyrs_release(vm);
}

int main(void) {
    lyr_init(NULL);
    lyric_script_abi_Budget none = { -1, -1, -1 };
    int64_t vm = 0;
    ok(lyrs_vm_new(NULL, &vm), 0, "vm");

    /* a source with an error is a status, the error's message from lyr_take_error */
    int64_t bad = 0;
    check(lyrs_vm_load(vm, "bad.lyrs", "pub fn f(): int = \"no\"\n", 0, &bad) == LYR_ERROR, "a bad source");
    check(strstr(taken(), "bad.lyrs:1:") != NULL, "its message names the place");

    int64_t inst = 0;
    int64_t seeded = 0;
    ok(lyrs_options_new(&seeded), 0, "options");
    ok(lyrs_options_seed(seeded, 42), 0, "a seed");
    ok(lyrs_vm_load(vm, "abi.lyrs", source, seeded, &inst), 0, "load");
    lyrs_release(seeded);
    int64_t r = 0;
    ok(lyrs_instance_init(inst, none, &r), 0, "init");
    int64_t kind = -1;
    ok(lyrs_result_kind(r, &kind), 0, "init's kind");
    check(kind == 0, "init gives a value");
    lyrs_release(r);

    /* scalars */
    int64_t a = 0, b = 0, v = 0, n = 0;
    lyrs_int(40, &a);
    lyrs_int(2, &b);
    int64_t args[3] = { a, b, 0 };
    ok(lyrs_instance_call(inst, "add", args, 2, none, &r), 0, "add");
    ok(lyrs_result_value(r, &v), 0, "add's value");
    ok(lyrs_value_int(v, &n), 0, "add's int");
    check(n == 42, "40 + 2");
    lyrs_release(r);
    lyrs_release(v);

    int64_t f = 0;
    double half = 0;
    lyrs_float(5.0, &f);
    ok(lyrs_instance_call(inst, "half", &f, 1, none, &r), 0, "half");
    lyrs_result_value(r, &v);
    ok(lyrs_value_float(v, &half), 0, "half's float");
    check(half == 2.5, "5 / 2");

    int64_t c = 0;
    uint32_t next = 0;
    lyrs_char('a', &c);
    ok(lyrs_instance_call(inst, "next", &c, 1, none, &r), 0, "next");
    lyrs_result_value(r, &v);
    ok(lyrs_value_char(v, &next), 0, "next's char");
    check(next == 'b', "a + 1");

    /* text both ways, a NUL among its bytes */
    int64_t s = 0;
    ok(lyrs_str((uint8_t *)"w\0rld", 5, &s), 0, "a string");
    ok(lyrs_instance_call(inst, "greet", &s, 1, none, &r), 0, "greet");
    lyrs_result_value(r, &v);
    int64_t len = 0;
    ok(lyrs_value_text(v, NULL, 0, &len), 0, "measure");
    check(len == 8, "its length with the NUL");
    char buf[16] = { 0 };
    lyrs_value_text(v, (uint8_t *)buf, sizeof buf, &len);
    check(memcmp(buf, "hi w\0rld", 8) == 0, "the bytes");
    /* a buffer too small takes what fits */
    memset(buf, 0, sizeof buf);
    lyrs_value_text(v, (uint8_t *)buf, 2, &len);
    check(len == 8 && strcmp(buf, "hi") == 0, "a short buffer");

    /* a list */
    int64_t xs[3];
    lyrs_int(1, &xs[0]);
    lyrs_int(2, &xs[1]);
    lyrs_int(3, &xs[2]);
    int64_t list = 0;
    ok(lyrs_list(xs, 3, &list), 0, "a list");
    ok(lyrs_instance_call(inst, "total", &list, 1, none, &r), 0, "total");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 6, "1 + 2 + 3");

    /* a map, back in its order */
    int64_t keys[2], vals[2], map = 0;
    lyrs_str((uint8_t *)"a", 1, &keys[0]);
    lyrs_str((uint8_t *)"b", 1, &keys[1]);
    lyrs_int(10, &vals[0]);
    lyrs_int(20, &vals[1]);
    ok(lyrs_map(keys, vals, 2, &map), 0, "a map");
    ok(lyrs_instance_call(inst, "count", &map, 1, none, &r), 0, "count");
    lyrs_result_value(r, &v);
    int64_t entries = 0, k2 = 0, v2 = 0;
    ok(lyrs_value_length(v, &entries), 0, "the map's length");
    check(entries == 3, "three entries");
    lyrs_value_key(v, 2, &k2);
    lyrs_value_item(v, 2, &v2);
    check(strcmp(text(k2), "n") == 0, "the new key last");
    lyrs_value_int(v2, &n);
    check(n == 2, "its value");
    int64_t kk = 0;
    ok(lyrs_value_kind(v, &kk), 0, "the map's kind");
    check(kk == 7, "a map");

    /* a panic of the script is a result; the instance goes on */
    ok(lyrs_instance_call(inst, "boom", NULL, 0, none, &r), 0, "boom");
    lyrs_result_kind(r, &kind);
    check(kind == 2, "a panic");
    char code[32] = { 0 };
    lyrs_result_code(r, (uint8_t *)code, sizeof code - 1, &len);
    check(strncmp(code, "LYS-RT", 6) == 0, "its code");
    check(strstr(message(r), "index") != NULL, "its message");

    /* the budget halts a call, resume goes on */
    lyric_script_abi_Budget little = { 100, -1, -1 };
    ok(lyrs_instance_call(inst, "spin", NULL, 0, little, &r), 0, "spin");
    lyrs_result_kind(r, &kind);
    check(kind == 3, "halted");
    int64_t phase = -1;
    lyrs_instance_phase(inst, &phase);
    check(phase == 4, "suspended");
    ok(lyrs_instance_resume(inst, none, &r), 0, "resume");
    lyrs_result_value(r, &v);
    lyrs_value_int(v, &n);
    check(n == 100000, "the loop's end");

    /* a started call that waits, stepped to its end */
    int64_t done = 0;
    ok(lyrs_instance_start(inst, "nap", NULL, 0, none, &done), 0, "start");
    check(done == 0, "it waits");
    bool resting = false;
    lyrs_instance_resting(inst, &resting);
    check(resting, "a call waiting for a timer rests");
    int steps = 0;
    LyrStatus stepped = LYR_OK;
    while (stepped == LYR_OK && done == 0 && steps < 1000000) {
        stepped = lyrs_instance_step(inst, false, none, &done);
        steps++;
    }
    check(stepped == LYR_OK && done != 0, "stepped to the end");
    lyrs_result_value(done, &v);
    lyrs_value_int(v, &n);
    check(n == 7, "nap's value");

    /* the host's mistakes are statuses */
    check(lyrs_value_int(s, &n) == LYR_ERROR, "a string read as an int");
    check(strstr(taken(), "is no int") != NULL, "said so");
    check(lyrs_instance_call(vm, "add", NULL, 0, none, &r) == LYR_ERROR, "a VM as an instance");
    check(strstr(taken(), "is no instance") != NULL, "said so");
    check(lyrs_instance_call(inst, "add", NULL, 0, none, &r) == LYR_ERROR, "too few arguments");
    check(strstr(taken(), "takes 2 arguments") != NULL, "said so");
    check(lyrs_release(a) == LYR_OK, "a release");
    check(lyrs_release(a) == LYR_ERROR, "a second release");
    check(lyrs_value_int(a, &n) == LYR_ERROR, "a released number");
    check(lyrs_value_int(987654321, &n) == LYR_ERROR, "a number never given");
    check(lyrs_value_int(0, &n) == LYR_ERROR, "zero");

    /* abort ends it */
    ok(lyrs_instance_abort(inst, &r), 0, "abort");
    lyrs_result_kind(r, &kind);
    check(kind == 4, "aborted");
    check(lyrs_instance_call(inst, "add", args, 2, none, &r) == LYR_ERROR, "no call after abort");
    lyrs_release(inst);
    lyrs_release(vm);

    host();
    reloading();
    options();
    printf("abi: %d checks, %d failed\n", checks, failed);
    return failed == 0 ? 0 : 1;
}
