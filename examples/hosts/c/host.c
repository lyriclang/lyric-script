/* A host of C's (design/v1, 11 Emb b; the close of S8): a game that gives its mods the module
 * `host.game`, implemented in C through liblyric_script. A mod runs under a budget: one that loops
 * forever is halted and aborted, and the game goes on; one that asks for a right the game does not
 * give does not load. At its end the game reloads a mod while it runs (lyrs_instance_reload): the
 * mod keeps its state, a new version that does not compile is refused, a @Migrate hook changes the
 * type of a counter, and a callback kept before the reload is stale after it. Last, the game loads a
 * mod under options of its own (lyrs_options_new), gives up a halted call and keeps the mod
 * (lyrs_instance_cancel), answers a mod's question later (lyrs_call_park), and keeps an object of
 * the mod's across a reload (lyrs_instance_create).
 *
 * Built against the library and its header from `lyric5 build --lib`:
 *   zig cc examples/hosts/c/host.c -I out/debug/<target> out/debug/<target>/liblyric_script.a <libs> */
#include <stdio.h>
#include <string.h>
#include "lyric_script.h"

typedef lyric_script_abi_Budget Budget;

static const Budget unlimited = { -1, -1, -1 };

/* the game's world */
static int64_t score = 0;

/* [guide: c-module] */
static const char *gameModule =
    "fn say(text: string)\n"
    "fn add(points: int): int\n"
    "fn score(): int\n"
    "@Requires(\"cheats\")\n"
    "fn setScore(n: int)\n";
/* [/guide: c-module] */

static const char *eventsModule =
    "fn hold(f: fn(int) -> int): void\n"
    "fn ask(question: string): string\n";

static const char *mod =
    "import host.game { add, say, score }\n"
    "pub fn onTick(n: int): int {\n"
    "    say(f\"tick {n}\")\n"
    "    return add(n * 10)\n"
    "}\n"
    "pub fn spin(): int {\n"
    "    var i = 0\n"
    "    while (true) {\n"
    "        i += 1\n"
    "    }\n"
    "    return i\n"
    "}\n";

static const char *cheat =
    "import host.game { setScore }\n"
    "pub fn win() {\n"
    "    setScore(1000000)\n"
    "}\n";

/* the mod of the reload scene, in four versions: the first, a second that changes `visit` and gives
 * `Hero` a field, one that does not compile, and one that changes the type of `visits` */
static const char *reload1 =
    "import host.events { hold }\n"
    "class Hero {\n"
    "    var name: string\n"
    "    var hp: int\n"
    "}\n"
    "var visits = 0\n"
    "var hero = Hero { name = \"Ada\", hp = 10 }\n"
    "var party: Hero[] = [hero]\n"
    "let edition = \"one\"\n"
    "fn bonus(n: int): int = n + 1\n"
    "hold(bonus)\n"
    "pub fn visit(): int {\n"
    "    visits += 1\n"
    "    hero.hp += 2\n"
    "    return visits\n"
    "}\n"
    "pub fn describe(): string = f\"{edition}: visits={visits} hp={hero.hp} party={party[0].hp}\"\n";

static const char *reload2 =
    "import host.events { hold }\n"
    "class Hero {\n"
    "    var name: string\n"
    "    var hp: int\n"
    "    var mana: int = 5\n"
    "}\n"
    "var visits = 0\n"
    "var hero = Hero { name = \"Ada\", hp = 10 }\n"
    "var party: Hero[] = [hero]\n"
    "let edition = \"two\"\n"
    "fn bonus(n: int): int = n + 100\n"
    "hold(bonus)\n"
    "pub fn visit(): int {\n"
    "    visits += 10\n"
    "    hero.hp += 2\n"
    "    return visits\n"
    "}\n"
    "pub fn describe(): string =\n"
    "    f\"{edition}: visits={visits} hp={hero.hp} mana={hero.mana} party={party[0].hp}\"\n";

static const char *reload3 =
    "var visits = 0\n"
    "pub fn visit(): int = \"ten\"\n";

static const char *reload4 =
    "import host.events { hold }\n"
    "class Hero {\n"
    "    var name: string\n"
    "    var hp: int\n"
    "    var mana: int = 5\n"
    "}\n"
    "var visits: float = 0.0\n"
    "@Migrate\n"
    "fn visits(old: int): float = old as float + 0.5\n"
    "var hero = Hero { name = \"Ada\", hp = 10 }\n"
    "var party: Hero[] = [hero]\n"
    "let edition = \"four\"\n"
    "fn bonus(n: int): int = n + 1000\n"
    "hold(bonus)\n"
    "pub fn visit(): int {\n"
    "    visits += 1.0\n"
    "    hero.hp += 2\n"
    "    return visits as int\n"
    "}\n"
    "pub fn describe(): string =\n"
    "    f\"{edition}: visits={visits} hp={hero.hp} mana={hero.mana} party={party[0].hp}\"\n";

/* the mod of the last scene, in two versions: the second gives `Door` a field */
static const char *keeper1 =
    "import host.events { ask }\n"
    "import host.game { say }\n"
    "pub class Door {\n"
    "    var name: string\n"
    "    var knocks: int = 0\n"
    "}\n"
    "pub fn knock(d: Door) {\n"
    "    d.knocks += 1\n"
    "}\n"
    "pub fn greet(): string {\n"
    "    let who = ask(\"who is there?\")\n"
    "    println(f\"greeting {who}\")\n"
    "    return \"hello \" + who\n"
    "}\n"
    "pub fn patrol() {\n"
    "    defer {\n"
    "        say(\"patrol over\")\n"
    "    }\n"
    "    var rounds = 0\n"
    "    while (true) {\n"
    "        rounds += 1\n"
    "    }\n"
    "}\n";

static const char *keeper2 =
    "pub class Door {\n"
    "    var name: string\n"
    "    var knocks: int = 0\n"
    "    var color: string = \"green\"\n"
    "}\n"
    "pub fn knock(d: Door) {\n"
    "    d.knocks += 10\n"
    "}\n";

/* what failed last, as the runtime says it */
static const char *failure(void) {
    static char said[512];
    LyrError e;
    said[0] = 0;
    if (lyr_take_error(&e) != LYR_OK && e.message != NULL) {
        snprintf(said, sizeof said, "%s", e.message);
    }
    return said;
}

static int64_t intValue(int64_t n) {
    int64_t v = 0;
    lyrs_int(n, &v);
    return v;
}

/* [guide: c-functions] */
/* host.game.say: the mod's line in the game's log */
static int64_t say(void *userdata, int64_t call, int64_t *args, int64_t count) {
    char text[256];
    int64_t n = 0, v = 0;
    (void)userdata, (void)call, (void)count;
    lyrs_value_text(args[0], (uint8_t *)text, sizeof text - 1, &n);
    text[n < (int64_t)sizeof text - 1 ? n : (int64_t)sizeof text - 1] = 0;
    printf("mod: %s\n", text);
    lyrs_void(&v);
    return v;
}
/* [/guide: c-functions] */

/* [guide: c-add] */
static int64_t add(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t points = 0;
    (void)userdata, (void)call, (void)count;
    lyrs_value_int(args[0], &points);
    score += points;
    return intValue(score);
}
/* [/guide: c-add] */

static int64_t getScore(void *userdata, int64_t call, int64_t *args, int64_t count) {
    (void)userdata, (void)call, (void)args, (void)count;
    return intValue(score);
}

static int64_t setScore(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t v = 0;
    (void)userdata, (void)call, (void)count;
    lyrs_value_int(args[0], &score);
    lyrs_void(&v);
    return v;
}

/* [guide: c-hold] */
/* host.events.hold: the game keeps the callback the mod gives it */
static int64_t kept = 0;

static int64_t hold(void *userdata, int64_t call, int64_t *args, int64_t count) {
    int64_t v = 0;
    (void)userdata, (void)count;
    lyrs_call_keep(call, args[0], &kept);
    lyrs_void(&v);
    return v;
}
/* [/guide: c-hold] */

/* [guide: c-ask] */
/* host.events.ask: the game does not know yet; it answers the wait later */
static int64_t question = 0;

static int64_t ask(void *userdata, int64_t call, int64_t *args, int64_t count) {
    (void)userdata, (void)args, (void)count;
    lyrs_call_park(call, &question);
    return 0;
}
/* [/guide: c-ask] */

/* [guide: c-show] */
/* how a call ended, as the game shows it */
static void show(const char *what, int64_t r) {
    int64_t kind = -1, v = 0, n = 0;
    lyrs_result_kind(r, &kind);
    if (kind == 0) {
        lyrs_result_value(r, &v);
        lyrs_value_int(v, &n);
        printf("%s = %lld\n", what, (long long)n);
        lyrs_release(v);
    } else if (kind == 3) {
        printf("%s = halted by its budget\n", what);
    } else if (kind == 4) {
        printf("%s = aborted\n", what);
    } else {
        printf("%s = ended as kind %lld\n", what, (long long)kind);
    }
    lyrs_release(r);
}
/* [/guide: c-show] */

/* the text a value holds, in a buffer of the caller's */
static const char *textOf(int64_t v, char *buf, size_t size) {
    int64_t n = 0;
    lyrs_value_text(v, (uint8_t *)buf, (int64_t)size - 1, &n);
    buf[n < (int64_t)size - 1 ? n : (int64_t)size - 1] = 0;
    return buf;
}

/* a function of the mod that gives an int or a string, printed as `name() = ...` */
static void callMod(int64_t inst, const char *name) {
    int64_t r = 0, v = 0, kind = -1, n = 0;
    char buf[256];
    lyrs_instance_call(inst, name, NULL, 0, unlimited, &r);
    lyrs_result_kind(r, &kind);
    lyrs_result_value(r, &v);
    if (kind != 0) {
        printf("%s() = ended as kind %lld\n", name, (long long)kind);
    } else if (strcmp(name, "describe") == 0) {
        printf("%s() = %s\n", name, textOf(v, buf, sizeof buf));
    } else {
        lyrs_value_int(v, &n);
        printf("%s() = %lld\n", name, (long long)n);
    }
    lyrs_release(r);
}

/* the callback the game kept, called with 4 */
static void callKept(const char *label, int64_t cb, int64_t inst) {
    int64_t arg = intValue(4), r = 0, kind = -1, v = 0, n = 0;
    lyrs_instance_invoke(inst, cb, &arg, 1, unlimited, &r);
    lyrs_result_kind(r, &kind);
    if (kind == 0) {
        lyrs_result_value(r, &v);
        lyrs_value_int(v, &n);
        printf("%s(4) = %lld\n", label, (long long)n);
    } else {
        printf("%s(4) = %s\n", label, kind == 5 ? "stale" : "ended otherwise");
    }
    lyrs_release(arg);
    lyrs_release(r);
}

/* [guide: c-reload] */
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
/* [/guide: c-reload] */

/* the close of S9: a mod is reloaded while it runs and keeps its state */
static void reloadScene(int64_t vm) {
    int64_t inst = 0, r = 0, first = 0;
    printf("\nreload:\n");
    if (lyrs_vm_load(vm, "reload.lyrs", reload1, 0, &inst) != LYR_OK) {
        printf("the reload mod: %s\n", failure());
        return;
    }
    lyrs_instance_init(inst, unlimited, &r);
    lyrs_release(r);
    first = kept;
    callMod(inst, "describe");
    callMod(inst, "visit");
    callMod(inst, "visit");
    callMod(inst, "visit");
    callMod(inst, "describe");
    callKept("kept", first, inst);
    /* a new `visit`, a class with a field more: the counter and the object stay */
    reloadMod(inst, "v2", reload2);
    callMod(inst, "describe");
    callMod(inst, "visit");
    callMod(inst, "describe");
    callKept("kept", first, inst);
    callKept("kept anew", kept, inst);
    /* a version that does not compile is refused, the mod answers as before */
    reloadMod(inst, "v3", reload3);
    callMod(inst, "visit");
    /* the counter changes its type: its hook gives the new value */
    reloadMod(inst, "v4", reload4);
    callMod(inst, "describe");
    callMod(inst, "visit");
    lyrs_release(inst);
}

/* a field of a held object, printed */
static void showField(int64_t inst, int64_t object, const char *name) {
    int64_t v = 0, kind = -1, n = 0;
    char buf[64];
    if (lyrs_instance_get_field(inst, object, name, &v) != LYR_OK || v == 0) {
        printf("door.%s: not there\n", name);
        return;
    }
    lyrs_value_kind(v, &kind);
    if (kind == 5) {
        printf("door.%s = %s\n", name, textOf(v, buf, sizeof buf));
    } else {
        lyrs_value_int(v, &n);
        printf("door.%s = %lld\n", name, (long long)n);
    }
    lyrs_release(v);
}

/* [guide: c-output] */
/* what the mod prints comes here, stream 1 the output and 2 the errors */
static void scriptOut(void *userdata, int64_t stream, uint8_t *bytes, int64_t count) {
    (void)userdata, (void)stream;
    printf("script: %.*s", (int)count, (const char *)bytes);
}
/* [/guide: c-output] */

static void keeperScene(int64_t vm) {
    int64_t options = 0, inst = 0, r = 0, v = 0, done = 0, answer = 0, door = 0, reload = 0;
    bool waited = false;
    char buf[64];
    printf("\nkeeper:\n");
    /* [guide: c-options] */
    lyrs_options_new(&options);
    lyrs_options_seed(options, 7);
    lyrs_options_output(options, scriptOut, NULL);
    if (lyrs_vm_load(vm, "keeper.lyrs", keeper1, options, &inst) != LYR_OK) {
        printf("the keeper mod: %s\n", failure());
        return;
    }
    lyrs_release(options);
    /* [/guide: c-options] */
    lyrs_instance_init(inst, unlimited, &r);
    lyrs_release(r);

    /* giving up: the loop is halted, its defer runs, the mod stays */
    /* [guide: c-cancel] */
    Budget little = { 1000, -1, -1 };
    lyrs_instance_call(inst, "patrol", NULL, 0, little, &r);
    show("patrol()", r);
    lyrs_instance_cancel(inst, unlimited, &r);
    int64_t kind = -1;
    lyrs_result_kind(r, &kind);
    printf("cancel: %s\n", kind == 0 ? "given up" : "not given up");
    lyrs_release(r);
    /* [/guide: c-cancel] */

    /* answering later: the call waits until the game answers */
    /* [guide: c-answer] */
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
    /* [/guide: c-answer] */

    /* an object the game made and holds, over a reload */
    /* [guide: c-objects] */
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
    /* [/guide: c-objects] */
    lyrs_release(inst);
}

int main(void) {
    if (lyr_init(NULL) != LYR_OK) {
        return 1;
    }
    /* [guide: c-register] */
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
    /* [/guide: c-register] */

    /* [guide: c-load] */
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
    /* [/guide: c-load] */
    /* [guide: c-halt] */
    Budget little = { 100000, -1, -1 };
    lyrs_instance_call(inst, "spin", NULL, 0, little, &r);
    show("spin()", r);
    lyrs_instance_abort(inst, &r);
    show("abort", r);
    lyrs_release(inst);
    /* [/guide: c-halt] */

    int64_t cheater = 0;
    if (lyrs_vm_load(vm, "cheat.lyrs", cheat, 0, &cheater) != LYR_OK) {
        printf("the cheat: %s\n", failure());
    } else {
        printf("the cheat loaded\n");
        lyrs_release(cheater);
    }
    printf("score = %lld\n", (long long)score);
    reloadScene(vm);
    keeperScene(vm);
    lyrs_release(vm);
    return 0;
}
