# 14 — Migration und Umsetzungsplan

Entschieden 2026-10-28 (Maintainer, im Fragedialog). Die Bereiche 14 (Migration) und 15
(Umsetzungsplan) sind auf Wunsch des Maintainers **zusammengelegt**. Das Ergebnis der Runde: der
Plan von hier bis `lyric-script 1.0.0`. Grundlage: alle Entscheidungen in 00–12.

## Teil 1 — Migration

Es gibt keine 4.x-Linie und keine Nutzer, die zu schützen wären (00). Zu übertragen ist:

| Korpus | Umfang | Wohin |
|---|---|---|
| 4.6-Beispiele (`examples/`, `stdlib-tests/`) | ~5k Zeilen Lyric | Beispiele und Abnahmetests für Script |
| 4.6-Tests (C#) | 62,7k Zeilen | **Verhaltensorakel**: wo die Sprache gleich bleibt, prüfen Tests gegen 4.6, gebaut aus dem Tag |
| 4.x-Konformanzsuite (`lyric-spec` Branch `script`, 158 Fälle) | | Quelle für Testideen; die Script-Suite entsteht neu |
| 4.6-Standardbibliothek | 8,4k Zeilen | **keine Vorlage** (12 Src: API und native Schicht aus Lyric 5) |
| Lyric-5-Code | | `lyric-script fix --from-lyric5` (09 Cmp) |

| # | Frage | Entscheidung |
|---|---|---|
| Fx | 4.6-Code nach Script | **Kette über Lyric 5**: `lyric fix --from-4` (Lyric 5 M16, gegen Grammatik und Guide geprüfter Regelkatalog) und dann `lyric-script fix --from-lyric5`; `lyric-script fix --from-4` ist eine dünne Hülle, die die Kette ruft, wenn `lyric` installiert ist. Kein zweiter 4.x-Parser. |
| Repo | `lyriclang/lyric-script` | **Schnitt im selben Repo**: Tag `v4.6-final` (nie veröffentlicht; der C#-Baum bleibt daraus baubar, als Orakel), Branch `archive/4.x`, `docs/archive/4.x/` (Grammar, Guide, Bytecode.md); `main` = Lyric-Script 1.0 in Lyric 5 (`design/v1/`, Pakete, `std/`, `tests/`). Wie Lyric 5 M0. |
| Spec | Spezifikation | **Delta zu Lyric 5.0**: je Kapitel „Es gilt Lyric 5.0 §n mit folgenden Abweichungen" (die Tabelle aus 09 und 12), gepinnt auf die 5.0-Spec auf `lyric-spec` Branch `script` (ersetzt den 4.x-Text); **eigene Konformanzsuite** (`since: 1.0.0`) mit rotem und grünem Fall je Abweichung. Eine spätere Lyric-5-Edition übernimmt Script nur durch bewusste Entscheidung. |

Verworfen: eigenes `--from-4` mit eigenem Parser (zweiter Regelkatalog), kein Werkzeug (privater
4.x-Code ohne Weg); neues Repo (gespaltene Geschichte), C#-Baum bis 1.0 im Baum (zwei Toolchains,
C#-CI); vollständige eigene Spec (zweites Werk für eine weitgehend gleiche Sprache), keine formale
Spec (Widersprüche zwischen Spec und Compiler bleiben unsichtbar).

## Teil 2 — Umsetzungsplan

### Regeln

- **Rule 3** (CONTRIBUTING): jeder Meilenstein liefert ein laufendes Artefakt.
- **Vertikale Schnitte**: `lyric-script run hello.lyrs` kommt vor jeder Breite.
- **Spec-first als Delta**: jeder Meilenstein schreibt sein Delta-Kapitel und die Konformanzfälle
  (rot und grün je Abweichung) mit, nicht am Ende.
- **Messpunkte sind Ratchets** (11 Perf): warm ≤ 10 ms, kalt ≤ 50 ms, eingebettet ≤ 5 ms, leere
  Instanz ≤ 100 KiB, Bench-Suite ≥ 5× 4.6. **Verfehlt ein Messpunkt sein Ziel um mehr als 2×,
  wird der Plan neu geschnitten** — das Ziel wandert nicht still.
- **4.6 ist Orakel** (aus `v4.6-final` gebaut), wo die Sprache gleich bleibt.
- **Befunde in Lyric 5** gehen als Issues an `lyriclang/lyric`, nicht als Umgehungen in Script.
- **Größen** wie Lyric 5: S (Tage), M (1–2 Wochen), L (3–4 Wochen), XL (> 4 Wochen) an Sessions;
  > 100 % über der Größe → neu schneiden.
- **Arbeitsmodus** (Maintainer, 2026-10-28): **autonom wie Lyric 5** — Claude plant je Slice und
  implementiert, Commit und Push je Slice, PR je Meilenstein, CI selbst prüfen; der Maintainer
  reviewt und gibt an Meilensteingrenzen frei. Beobachtet wird, ob das Verständnis des Codes mit
  seiner Größe mithält (CLAUDE.md).
- **Start sofort** (Maintainer, 2026-10-28; 00 Z2 Strategie B), mit Vorsichtsregeln: eigener
  Clone/Worktree für Script und für den gepinnten Lyric-5-Bau, nie gleichzeitig mit
  Lyric-5-Testläufen (geteilte `/tmp`-Caches in WSL), Lyric-5-Befunde als Issues.

### Meilensteine

#### Phase 0 — Vorbereitung

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S0 Schnitt und Gerüst** | Repo-Schnitt (Repo); `design/v1` auf `main`; CI baut Lyric 5 aus einem festen Commit (A2c-Behelf bis Lyric 5 M15); Lyric-5-Pakete `lyric_script` (Compiler und VM als Bibliothek), `lyric-script` (CLI), `liblyricscript` (C-ABI, leer); `diagnostics.toml` mit Präfix `LYS-`; Delta-Skelett der Spec auf `lyric-spec` Branch `script` (Kapitelliste, Pin auf die Lyric-5.0-Spec); **Werte-Probe ausgewertet** (11 V2/V3/Gen bestätigt oder zurück in den Dialog) | `lyric-script --version` in der CI auf allen Tier-1-Zielen | M |

#### Phase 1 — Kern

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S1 VM-Kern** | Registerform, Instruktionsformat (8 Byte), Text-Assembler/Disassembler für Tests, getrennte Skalar-/Ref-Dateien, `HeapRef`-Objekte mit Kopf, Aufrufe, Operationen für `int`/`float`/`bool`/`char`, Skript-Paniken in der VM, Isolation von Lyric-5-Paniken, Fuel-Gerüst (11) | handgeschriebener Bytecode (fib, Schleifen, Objekte) läuft; **Messpunkt 1**: Mikro-Bench gegen 4.6 | L |
| **S2 Frontend-Kern** | Lexer mit Zeilenende-Regeln (09 NL), Parser (Script + angenommene Lyric-5-Formen, 09 Cmp), Resolver, Typprüfung für den Kern, Kotlin-Rückgaberegel, `int`→`float`, Registervergabe, Emitter, Top-Level-Code als `main` (07 Top), Bytecode-Cache | `lyric-script run hello.lyrs`; erste Zielprogramme; **Messpunkt 2**: Start warm/kalt | XL |
| **S3 Typsystem vollständig** | hybride Generics (Deskriptoren, Witness-Tabellen), Interfaces (`by`, `sealed`, Objektsicherheit), `??T`, Literal-Protokolle, Leer-Inferenz, Synthese (Compiler-Liste), `with`, Tupel, Patterns, Laufzeit-Deskriptoren für die Reflexion (03, 05, 09) | generischer Code und Interfaces in Skripten; Konformanzfälle | L |
| **S4 Fehler und Kontrolle** | VM-Ausnahmen, erschlossene Fehlermengen, geprüftes `throws`, `try?`/`try!`/`try … catch`, `catch (e in […])`, `defer`/`using`, `loop`/`break value`, `never` (05) | Fehlerbeispiele; Exit 1/101 | M |

#### Phase 2 — Programme

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S5 Module und Pakete** | Datei = Modul, Importe, Globale, Pfadregel, Prelude, `lyric-script.toml`, Lock, Git und Pfad, Frontmatter-Abhängigkeiten, Rechteklassen aus Importen (07) | Skriptprojekt aus mehreren Dateien mit Git-Abhängigkeit; Einzelskript mit Frontmatter | M |
| **S6 Koroutinen und Tasks** | Tasks auf VM-Frames, Scheduler je Instanz, Generatoren, `spawn`/`await`/`TaskScope` (Top-Level), Channels, `select`, `sleep`, `Timer`, `Semaphore`, Abbruch, `withTimeout`, I/O über Lyric-5-Tasks (07, 11) | nebenläufiges Beispiel | L |
| **S7 std-Kern** | native Kerntypen (`T[]`, `Map`/`Set` in Einfügereihenfolge, `string`, `BigInt`, `Bytes`); `core`, `iter`, `collections`, `string`, `fmt`, `math`, `io`, `fs` + `glob`, `path`, `process`, `os`, `time`, `random`, `test`, `cli`, `log`, `csv`; Rechtetabelle; Kostenregeln (12) | Zielprogramme Terminal-Werkzeug und Automatisierung (02) laufen; **Messpunkt 3**: Bench-Suite ≥ 5× 4.6 | XL |

#### Phase 2b — Der Script-Charakter (eingefügt 2026-12-10, 15 C9)

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **SC Script-Charakter** | Adapter an den Sammlungen, `sortedByKey`, `words()` (15 C6); `"""` ohne gemeinsame Einrückung (C5); Adapter `regex` und das Literal `re"…"` (C4); `json` mit dem `Json`-Enum, `parse`, `format` (aus S10 vorgezogen, ohne `Codable`); Befehlsliteral `` $`…` `` mit `ProcessError` (C2); Rechteklasse `clock`, Vertrauensliste, Verb `trust` (01 S4, C8); Signatur von `main` als Kommandozeile, Anweisungen vor `main` (C1, 07 Top); `-e`, `-n`, `-p`, `--begin`/`--end`, `-F`, `-` (C3) | die Zielprogramme in der Form von 15 C7 (`topwords`, `rename`, `grep`) in der CI auf allen Tier-1-Zielen; **die Skripte in `bench/` sind `.lyrs`** und werden so benutzt | L |

#### Phase 3 — Die Rolle

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S8 Sicherheit und Einbettung** | Rechte grob + fein, Abfrage, `--allow`/`-A`; Budget (Fuel, Deadline, Anhalten, `abort`); Allokationsbudget; Determinismus; Eigentum je Instanz, tiefe Kopie; `call`/`start`/`step`; Lyric-5-API `lyric_script`; C-ABI; Host-API `.lyrs` + `@ScriptApi`; Threadwechsel im Ruhezustand (01, 11) | Beispiel-Hosts in C und Lyric 5 mit einem Mod unter Budget; **Messpunkt 4**: eingebettet ≤ 5 ms, ≤ 100 KiB | L |
| **S9 Hot-Reload** | Typvergleich, Übernahmeplan, Umbau am Ort, `@Migrate`, Abbruch der Koroutinen, `Stale`, `var`/`let`/Anweisungs-Regel, Bericht, `run --watch` (01 S7) | Mod lädt neu und behält Zustand; Reload-Testsuite | L |
| **S10 std-Rest** | Adapter `compress`, `toml`, `codec`/`Codable` mit `json.decode`/`encode`, `http`, `net`, `uri`, `encoding`, `hash`, `crypto`, `term`; `reflect`-API (12, 09). *`regex` und `json` (`Json`-Enum) seit 2026-12-10 in SC.* | Zielprogramm „Daten" (JSON über HTTP) läuft in der Form von 15 C7 | L |

#### Phase 4 — Werkzeuge

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S11 Werkzeuge I** | `fmt`, `check`, `test` mit Doc-Tests, Diagnosekatalog + `explain` + NDJSON, Lints, `fix --from-lyric5`, `fix --from-4` (Kette), `doc`, `api` (12, 14) | Werkzeuge in der CI; Katalog geprüft | L |
| **S12 Werkzeuge II** | LSP, DAP, REPL (inkrementell), Editor-Erweiterungen mit zwei Sprachservern, `tree-sitter-lyric-script` (12) | Editor mit Diagnosen, Hover, Debugger; REPL | XL |
| **S13 Distribution** | `pack` mit vorgebauten Runtimes, `pack --native`, Archive je Tier-1 mit dem Kurznamen `lys`, Kanäle stable/`dev`, minisign, `toolchain` (12; `lys` unten) | `dev`-Build zum Herunterladen; `pack`-Binary auf allen Tier-1-Zielen | M |

#### Phase 5 — Release

| M | Inhalt | Artefakt | Größe |
|---|---|---|---|
| **S14 Migration, Spec, Guide** | 4.6-Beispiele über die Kette migriert (Abnahme), Delta-Spec 1.0 vollständig mit Suite, Guide, CHANGELOG (14) | Suite grün; Guide | L |
| **S15 Release 1.0.0** | alle Ratchets grün, Release-Checkliste, **gebaut gegen das veröffentlichte Lyric 5.0.0** | Tag `v1.0.0` | M |

### Abhängigkeiten

```
S0 → S1 → S2 → S3 → S4 → S5 → S6 → S7 → SC ─┬→ S8 → S9 ─┐
                                             └→ S10 ──────┴→ S11 → S12 → S13 → S14 → S15
```

| Außerhalb | Wofür | Stand |
|---|---|---|
| Lyric 5 aus festem Commit (A2c-Behelf) | S0 ff. | bis Lyric 5 M15 (`toolchain install`) |
| Lyric 5 Makros (M9b) | S8 `@ScriptApi` | fertig |
| Lyric 5 `fix --from-4` (M16) | S11/S14 Kette | offen |
| Lyric 5 5.0.0 veröffentlicht | S15 | offen |
| A1 / A2d / A3 an Lyric 5 | nur bei dynamischen nativen Modulen / verfehltem Durchsatz / Speichergrenze je Instanz | Türen |

### Größenordnung

Compiler ~25–35k Zeilen (das 4.6-Frontend: 33k C#), VM ~8–12k, Kerntypen und Adapter der std
~8–10k, std in Script ~10–15k, Werkzeuge ~10k — **zusammen 60–80k Zeilen Lyric 5 und Script**,
etwa so viel wie Lyric 5 selbst. Siebzehn Meilensteine (SC seit 2026-12-10), keine Termine.

### Türen ohne Meilenstein

Hot-Reload Stufe 3 (Funktionstausch am Ort); Live-Speichergrenze je Instanz (A3);
plattformübergreifender Determinismus (fdlibm); `dynamic`;
Unionen; optionale Parametertypen; `eval`; dynamischer Import; `reflect.construct`; Decorators;
Worker-Instanzen; Sichten (`Slice`); JIT; .NET-Paket und weitere Bindings; Notebook-Kernel;
Registry.

## S0 — Slices (Plan, 2026-10-28)

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S0a** | dieser Plan | — |
| **S0b Schnitt** | Tag `v4.6-final` und Branch `archive/4.x` auf `33339164` (der letzte reine 4.6-Baum); auf `main`: die C#-Toolchain, ihre Tests, Werkzeuge und Build-Dateien entfernt; `docs/archive/4.x/` nimmt Grammatik, Guide, Bytecode-Format, Pack-Format, die 4.x-Designnotizen, `STATUS.md`, `CHANGELOG.md` und die `examples/` (Eingabe von S14) auf; neue `README.md`, `STATUS.md`, `CHANGELOG.md`, `CONTRIBUTING.md` für die Script-Linie | der Baum enthält keinen C#-Code mehr; `v4.6-final` baut wie zuvor |
| **S0c Gerüst** | Lyric-5-Paket `lyric_script` (`lyric.toml`): Bibliotheksmodule `lyric_script.vm`, `lyric_script.compiler` (Platzhalter mit einem Test), Binary `lyric-script` (`--version`, `help`, Exit-Codes nach 12), C-ABI-Stub `lyrs_version()` über `@Export`; Version `1.0.0-dev`; `diagnostics.toml` mit Präfix `LYS-` (Format wie Lyric 5) | lokal unter WSL gegen den gepinnten Lyric-5-Bau: `lyric5 build`, `lyric5 test`, `lyric-script --version` |
| **S0d CI** | `lyric5.pin` (Commit von `lyriclang/lyric`); Workflow: Lyric 5 aus dem Pin auschecken, `lyric5` per NativeAOT bauen (Cache je Pin und Ziel), zig aus dessen `tooling/zig-version`; `lyric-script` bauen, testen und `--version` prüfen auf linux-x64, linux-arm64, win-x64, osx-arm64; die 4.x-Workflows fallen weg | PR-Lauf grün auf allen Tier-1-Zielen |
| **S0e Spec-Skelett** | `lyric-spec` Branch `script`: der 4.x-Text als Tag `script-4.x-final`, dann das Delta-Skelett (Kapitelliste nach Lyric 5.0, je Kapitel „Es gilt Lyric 5.0 §n mit folgenden Abweichungen", leere Suite mit `since: 1.0.0`); `spec.pin` hier | Skelett gemergt, Pin zeigt darauf |
| **S0f Werte-Probe** | Ergebnis der Probe (`design/v1/probes/werte/`) einchecken und in 11 eintragen: V2/V3/Gen bestätigt — oder die widerlegte Frage zurück in den Dialog | Probe-Bericht mit Kontrollen |
| **Abschluss** | `STATUS.md`: S0 erledigt mit Artefakt; PR, CI grün, Merge | `lyric-script --version` in der CI auf allen Tier-1-Zielen |

**Vorsichtsregeln** (14 Start): der gepinnte Lyric-5-Bau liegt in einem eigenen Worktree unter
WSL (`~/dev/projects/lyric-worktrees/script-pin`), nie im Checkout der Lyric-5-Session; keine
Lyric-5-Testläufe; Builds nicht, während eine Messprobe läuft.

## S1 — Slices (Plan, 2026-10-28)

Ziel aus der Meilensteintabelle: die VM als Lyric-5-Bibliothek, mit handgeschriebenem Bytecode
lauffähig, und **Messpunkt 1** gegen 4.6. S1 hat keine Sprachoberfläche (Bytecode ist intern,
11 Fmt) — kein Delta-Kapitel der Spec; die Laufzeitpanik-Codes (`LYS-RT…`) kommen in den
Diagnosekatalog.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S1a Instruktionen** | `Instr` (8 Byte, inline im Array: Opcode, drei 16-Bit-Operanden; Sprung- und Konstantenziele als Operand oder Folgewort), die Opcode-Tabelle des Kerns: Moves (Skalar, Ref), Konstanten (`int`, `float`, Konstantenpool), `int`- und `float`-Arithmetik, Vergleiche, `int`↔`float` (`as`, sättigend), `bool`-Logik, Sprünge (unbedingt, bedingt, fusionierter Vergleich+Sprung), `call`/`ret`, `panic` | Tabellentest: jeder Opcode hat Name, Operandenarten, Länge |
| **S1b Module und Funktionen** | `Function` (Name, Zahl der Skalar- und Ref-Register, Code, Konstanten, Zeilentabelle), `Module`, `TypeDesc` (Name, Skalar- und Ref-Felder mit Namen) — die Laufzeitform, die der Compiler in S2 erzeugt | Konstruktion und Prüfung der Grenzen (Registerindizes, Sprungziele) beim Laden eigener Module |
| **S1c Text-Assembler** | eine Textform für Tests (`.lyrsasm`): Funktionen mit Registerzahlen, Labels, Konstanten, Typen; Assembler und Disassembler | Rundreise Text → Modul → Text; Fehler mit Zeile |
| **S1d Interpreter** | Frames mit `scalars: uint64[]` und `refs: HeapRef[]` (V2), VM-eigener Frame-Stack (Co = A), Dispatch über `match` (Sprungtabelle, A2a), `call`/`ret` mit Argumenten in beiden Dateien; **Skript-Paniken erkennt die VM** (Überlauf über `checked*`, Division durch 0, Index) mit Backtrace aus den VM-Frames und Zeilen; ein Aufruf in die VM läuft an einer Lyric-5-Task-Grenze, eine Lyric-5-Panik wird `.Panic(intern)` (11) | fib, Schleifen, Überlauf, Division durch 0, Rekursionstiefe; Backtrace-Form |
| **S1e Objekte** | `interface HeapRef`, `ScriptObject` (Kopf: TypeDesc, besitzende Instanz, Typversion, Generation — die letzten drei als Felder ohne Verhalten bis S8/S9), `ScriptString` (V3 A'); Opcodes `new`, Feld lesen/schreiben (Skalar, Ref), Identitätsvergleich | Objektprogramme (verkettete Liste, Zähler in Objekten); Werte überleben eine GC-Sammlung (`lyr_gc_collect` erzwungen) |
| **S1f Fuel-Gerüst** | Zähler je Grundblock an Rückwärtssprüngen und Aufrufen; Erschöpfung hält an und meldet `.Suspended` (Fortsetzen in S8) | Endlosschleife mit Budget hält an der erwarteten Stelle an (deterministisch) |
| **S1g Kommandozeile** | `lyric-script asm <datei.lyrsasm>` — führt Bytecode-Text aus; in `help` als vorläufig markiert, entfällt mit `run` in S2 | Ende-zu-Ende in der CI |
| **S1h Messpunkt 1** | Mikro-Bench (fib, Schleifen, Felder in Objekten) in `bench/`, dieselben Programme für 4.6 (aus `v4.6-final`), dieselbe Maschine, Netzbetrieb; Ratchet ≥ 5×; **Entscheidung V3** (A4 = lyric#610 behoben? sonst Referenz-Moves messen, ggf. `Obj`) | Bericht `bench/README.md` mit Erwartung vorab und Kontrolle |
| **Abschluss** | STATUS, PR, CI grün, Merge, Tag `s1-complete` | handgeschriebener Bytecode läuft in der CI auf allen Tier-1-Zielen |

**Ergebnis Messpunkt 1 (2026-10-28, `bench/README.md`):** 4,3× im geometrischen Mittel (fib
3,2–3,5×, loop 6,0×, objects 4,0–4,2×) — Ziel ≥ 5× verfehlt, nicht um mehr als 2×, also kein
Neuzuschnitt; V3 bleibt A' (11). **Folge für den Plan:** S7 bekommt vor Messpunkt 3 einen Slice
„Aufrufpfad der VM" (Frames ohne `List`, aufgelöste Funktionstabelle, eine Wachstumsprüfung je
Aufruf, Fuel an Rücksprüngen statt je Aufruf), gemessen mit diesem Bench.

## S2 — Slices (Plan, Entwurf 2026-10-28)

Ziel aus der Meilensteintabelle: `lyric-script run hello.lyrs` — der Compiler für den Kern der
Sprache, vom Text bis zum Bytecode der VM aus S1, und **Messpunkt 2** (Start warm/kalt).
Spec-first: S2 schreibt die Delta-Kapitel 01 (lexikalisch) und 02 (Grammatik) für den Kern und
bringt den Läufer der Konformanzsuite.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S2a Spec und Suite** | Delta 01/02 für den Kern (Zeilenende-Regel 09 NL, Frontmatter, angenommene Lyric-5-Formen 09 Cmp); Kopfformat der Konformanzfälle (`since`, erwartete Ausgabe, Exit-Code oder Diagnose-Code) und ein Läufer, den die CI gegen `spec.pin` fährt | Läufer mit einem roten und einem grünen Fall |
| **S2b Lexer** | Token von Lyric 5 (39 reservierte Wörter, kontextuelle, Literale: Ganzzahlen mit `_`/Hex/Bin/Okt, Floats, `char`, Strings, `r"…"`, `"""…"""`, `f"…"`, `b"…"`), Kommentare (`//`, verschachteltes `/* */`, `///`, `//!`), Frontmatter, `#!`; **Zeilenende als Token mit den Fortsetzungsregeln** (09 NL), `+`/`-` am Zeilenanfang mit Warnung | Token-Goldtests; jede Fortsetzungsregel rot und grün |
| **S2c Parser** | AST des Kerns: Module mit Top-Level-Anweisungen, `fn` (Kotlin-Rückgaberegel), `struct`/`class`/`enum` ohne Payload, `let`/`var`, Zuweisung, `if`/`else` (auch als Ausdruck), `while`, `loop`/`break value`, `for` über Ranges, `return`, Ausdrücke mit der Präzedenztabelle von Lyric 5 (nicht-assoziative Vergleiche), Aufrufe mit benannten Argumenten, Feldzugriff, Struct-Initializer, `Point(1, 2)`; angenommene Lyric-5-Formen; Fehlerbehandlung je Anweisung | Parser-Goldtests; Fehler mit Position |
| **S2d Namen und Typen (Kern)** | Resolver (Scopes, eine Datei); Typprüfung für `int`, `float`, `bool`, `char`, `string`, Structs (unveränderlich), Klassen (`var`-Felder), Funktionen mit Parametertypen, `int`→`float` an `float`-Stellen und in gemischter Arithmetik (03 Mix), Prelude `print`/`println` | Typfehler mit Codes `LYS-SEM…`; Konformanzfälle |
| **S2e Codegen** | direkt vom getypten AST zu Bytecode, Register in einem Durchlauf (Lua): Locals fest, Temporäre stapelartig je Datei, Argumente oben auf den lebenden Registern (11, S1d-Aufrufkonvention); Top-Level-Anweisungen als `main` des Einstiegsmoduls (07 Top); `println` über einen **nativen Aufruf** (neuer Opcode `callnative`, Natives-Tabelle der VM) | die Zielprogramme ohne `std`-Breite; Bytecode-Goldtests über den Disassembler |
| **S2f Diagnosen** | Darstellung wie rustc (Lyric 5 W6): Code, Position, Ausschnitt, `help:`; NDJSON mit `--json`; Katalogeinträge `LYS-LEX…`, `LYS-PAR…`, `LYS-SEM…` | Text- und JSON-Goldtests |
| **S2g `run`** | `lyric-script run datei.lyrs` und `lyric-script datei.lyrs`; Bytecode-Cache (11 Fmt: Schlüssel Hash(Quelle + Compiler-Version)); Exit-Codes nach 12 | Ende-zu-Ende in der CI |
| **S2h Messpunkt 2** | Start `hello.lyrs` warm (Cache) und kalt, Ratchets ≤ 10 ms / ≤ 50 ms (11 Perf) | Bericht mit Erwartung vorab |
| **Abschluss** | STATUS, PR, CI, Merge, Tag `s2-complete` | `lyric-script run hello.lyrs` in der CI auf allen Tier-1-Zielen |

Offen für S3 und später: Generics, Interfaces, Optionals, Patterns, Fehler, Module.

*Nachtrag S2b (2026-10-28):* `check` wächst mit dem Compiler — erst der Lexer, dann Parser und
Typen —, damit die Konformanzsuite ab S2b läuft; die lexikalischen Codes spiegeln Lyric 5
(dieselbe Bedeutung wie die gleiche Nummer von `LYR-LEX`; Script-eigen zuerst ab 0100, seit S3b
ab 0900 — Lyric 5 belegt `SEM` bis 0232, und seine `SEM0101`/`SEM0102` braucht Script mit den
Labels selbst).

**Ergebnis S2 (2026-10-28):** `lyric-script run hello.lyrs` läuft in der CI auf allen
Tier-1-Zielen, dazu `fib` und `tally`; 97 Tests, 33 Konformanzfälle (Kapitel 01, 02 Kern, 03, 07,
08, 12, 14, 16 der Spec). Messpunkt 2: warm 1,36 ms, kalt 1,66 ms — beide Ratchets halten.
`run` kam schon mit S2e (der Ende-zu-Ende-Test brauchte es), S2g brachte den Cache. Entscheidungen,
die das Design präzisieren, stehen als offene Punkte in STATUS (P2–P5).

## S3 — Slices (Plan, Entwurf 2026-10-28)

Ziel aus der Meilensteintabelle: das Typsystem vollständig — generischer Code und Interfaces in
Skripten, mit Konformanzfällen. Spec-first wie S2: jedes Delta-Kapitel (03, 05, 09) bekommt seine
Regeln mit dem Slice, der sie baut. Was S2 als `LYS-NYI0001` meldet und zu S3 gehört, verschwindet
hier (Optionals, Tupel, Funktionswerte, Synthese, Definite Assignment).

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S3a Optionals** | `?T`, `null`, `??`, `!`, `?.` (flacht ab), `??=`, Eingrenzung über `!= null` und `if (let x = …)`, `?T`-Felder Default `null`; in der VM nach 11 V2: `?T` über einem Referenztyp ist die Referenz mit `nil`, sonst die Slots von `T` und ein Präsenz-Slot (`?int` zwei Skalar-Slots, `??int` drei) — dafür bekommt jeder Wert eine **Slot-Form** (Skalare, Referenzen) in Registern, Feldern, Globalen, Argumenten und Rückgaben (Rückgaben mit mehreren Slots in der VM) | Konformanzfälle rot/grün je Form; Panik `LYS-RT0004` bei `!` auf `null` |
| **S3b Definite Assignment, leere Literale** | `var x: int` ohne Wert mit Definite Assignment (03 T8); „Leer": die erste festlegende Verwendung bestimmt den Typ (03 Leer) | Fehler mit Vorschlag an der Deklaration |
| **S3c Tupel** | Tupeltypen, benannte Tupel (Etiketten), `t.0`, Destrukturierung in `let` und `for` | Konformanzfälle |
| **S3d Enums mit Werten, `match`, Patterns** | Varianten mit Nutzlast, `match` als Anweisung und Ausdruck, Patterns (Y6: Namen binden, `.Red`, Typ-Patterns, `=` als Feldtest, Bereiche, Oder), Erschöpfung, `is` mit Eingrenzung | Erschöpfungsfehler mit fehlenden Fällen |
| **S3e Funktionswerte** | Lambdas in drei Formen, nachlaufende Blöcke, `it`, Captures (Schleifenbindung je Durchlauf frisch, 02 C1), Funktionstypen, Methoden als Werte, lokale `fn` (Y11); VM: Closures (`Closure :: HeapRef`), indirekter Aufruf | Closure-Programme; Capture-Fälle |
| **S3f Interfaces** | Deklaration, Konformanzlisten, Default-Rümpfe, `by`, `sealed`, Objektsicherheit, `Any`; Interface-Werte und Aufrufe über Witness-Tabellen (11 Gen) | Konformanzfälle; Fehler der Objektsicherheit |
| **S3g Generics** | generische Funktionen, Structs, Klassen, Enums; Constraints; hybride Instanziierung (eine geteilte Kopie für Referenztypen, je eine für `int`/`float`/`bool`/`char`, 11 Gen) mit Typ-Deskriptoren | generische Programme; Bytecode-Goldtests der Kopien |
| **S3h Synthese, `with`, Literal-Protokolle** | `Equatable`/`Hashable`/`Debug` für Structs, Enums, Tupel (03 Eq), `{x}` über `Debug`, `Display`; `with` (W1–W8); `From…Literal` an Stellen mit Zieltyp (03 Lit) | `==` auf Structs; Druckform; `with`-Fälle |
| **S3i Laufzeit-Deskriptoren** | Typ-Deskriptoren zur Laufzeit für `is` und die Reflexion (09 Rf: `typeOf`), Typargumente bleiben erhalten | `typeOf([1, 2])` sagt `int[]` (sobald S7 die Listen bringt: der Deskriptor ist da) |
| **Abschluss** | STATUS, PR, CI, Merge, Tag `s3-complete` | generischer Code und Interfaces in Skripten in der CI |

Reihenfolge: a–e vor f–g (Interfaces und Generics bauen auf Optionals, Tupeln und Funktionswerten
auf), h nach f (Synthese braucht die Interfaces), i zuletzt.

**S3a, Ergebnis.** Optionals wie Lyric 5 §3.1–3.3 mit dessen Codes; Slot-Formen nach 11 V2,
Rückgaben mit mehreren Slots. Eingrenzung endet an einer Zuweisung, eine Schleife, die die Bindung
schreibt, grenzt in keinem Durchlauf ein; ein zweiter Test grenzt erneut ein. Nachgezogen in S3b
(Abgleich mit §3.2): Eingrenzung auch hinter einem Zweig, der mit `break` oder `continue` endet,
im mehrzeiligen Wert-`if`, und `==` auf `?T` (Regel 7: beide leer oder beide gleich; ein `T` auf
einer Seite wird zu `?T`).

**S3b, präzisiert.**

- *Definite Assignment* wie Lyric 5 §7.1 Regel 5 (`LYS-SEM0018`), im Checker in Quellreihenfolge
  mitgeführt: die Menge der Bindungen ohne Wert, die noch nicht auf jedem Weg zugewiesen sind.
  Zweige vereinigen ihre Mengen, ein Zweig, der nicht herauskommt (`return`, `break`, `continue`,
  `never`), trägt nichts bei; `while` und `for` hinterlassen den Stand vor dem Rumpf, `loop` den
  seiner `break`s; die rechte Seite von `&&`, `||`, `??`, `??=` und die Argumente hinter `?.`
  zählen nicht. Später zuweisen lässt sich nur ein `var`; ein `let` ohne Wert ist wie in Lyric 5
  nie schreibbar (`LYS-SEM0019`).
- Eine *globale* Bindung des Skripts braucht ihren Wert an der Deklaration (`LYS-SEM0903`):
  Funktionen lesen sie zu jeder Zeit, auch bevor der Skriptcode sie zuweist (offener Punkt P8).
- *Leer* für `var x = null` (in einer Funktion und im Skriptcode): die Funktion wird in zwei
  Läufen geprüft. Der erste schweigt und sucht die erste festlegende Verwendung in
  Quellreihenfolge — eine Zuweisung, `??=`, der Wert an einer Stelle mit Zieltyp (Argument,
  Rückgabe, getypte Bindung, Feld); der zweite prüft mit dem gefundenen Typ `?T`. Findet sich
  keine, meldet der zweite `LYS-SEM0010` an der Deklaration mit dem Vorschlag `var x: ?T = null`.
  Funktionen, deren Ergebnistyp erst ihr Rumpf festlegt, prüft der stille Lauf nicht mit. Ein
  `let x = null` bleibt `LYS-SEM0010` (ein `let` bekommt nie einen zweiten Wert).
- Leere Sammlungsliterale `[]` und `[:]` gehen mit den Literalen in S7 denselben Weg.

**S3b, Ergebnis.** Wie präzisiert; die Definite-Assignment-Menge wird nie an Ort verändert
(jeder gespeicherte Stand bleibt gültig), ein Lauf über die Kinder einer Anweisung (`stmtAny`)
ersetzt den Schreib-Lauf von S3a. 115 Tests, 55 Konformanzfälle.

**S3c, Ergebnis.** Tupel nach Lyric 5 §6 Regeln 1–5. In der VM ist ein Tupel die Slots seiner
Elemente hintereinander, inline wie ein Optional (11 V2) — kein Objekt, `t.k` liest an seinem
Platz. Etiketten fahren im Typ mit, zählen aber nicht zu seiner Gleichheit (Lyric 5 §6 Regel 3).
Gleichheit, Hash und Druckform (Regel 6) kommen mit der Synthese in S3h, `for ((a, b) in …)` mit
den Sammlungen in S7. 119 Tests, 61 Konformanzfälle.

**S3d, Ergebnis.** Enums mit Nutzlast, `match` und die Muster nach Lyric 5 §4 und §9, in vier
Teilen (d1 Deklaration und Bau, d2 `match` und Muster, d3 Abdeckung, d4 Muster in `if let`,
`while let`, `let … else`). Darstellung: ein Enum ohne Nutzlast ist ein `int`; eines mit Nutzlast
eine Referenz auf ein unveränderliches Objekt, ein VM-Typ je Variante mit dem Tag als erstem
Skalar — wie ein Struct, also rekursiv ohne `Box` (Abweichung von Lyric 5 §4.1 Regeln 3–4, Folge
aus 03). Ein `match` senkt zu verschachtelten `if`s über einen einmal gehaltenen Wert; ein
Wächter bindet in seiner Bedingung und im Arm, ein Oder-Muster bindet je Name den Wert der
passenden Alternative. Abdeckung nach Maranget über einen vereinfachten Musterraum, der Zeuge
als Muster geschrieben; unerreichbare Arme nach Lyric 5s enger Regel. Typ-Muster kommen mit S3f
(Interface-Werte), Array-Muster mit S7. 129 Tests, 71 Konformanzfälle.

**S3e, präzisiert (Entwurf).** Funktionswerte nach Lyric 5 03 §8 ohne `inline fn` und vorerst ohne
`throws` (S4).

- *Darstellung.* Ein Funktionswert ist ein Objekt eines VM-Typs je Lambda: Skalarfeld 0 ist der
  Funktionsindex, danach die Captures. Eine Lambda-Funktion nimmt das Objekt als ersten
  Referenzparameter (Lokale 0); `call.v` (neu, Basen wie `call`) liest den Index aus dem
  Objekt an der Ref-Basis. Freie und statische Funktionen und gebundene Methoden als Werte
  bekommen je eine Thunk-Funktion mit diesem ersten Parameter (gecacht je Ziel).
- *Captures* (§8.3): ein `let` (und ein Parameter, `this`) als Kopie beim Bau; ein `var` in einer
  Zelle (VM-Typ je Slot-Form), die Funktion und Lambda teilen. Der Checker markiert die
  eingefangene Lokale als `boxed`; der Codegen legt die Zelle bei der Deklaration an
  (`SetLocal`, neu `DeclareLocal` für `var x: T` ohne Wert) — eine Bindung im Schleifenrumpf
  bekommt so je Durchlauf eine frische Zelle (02 C1). Verschachtelte Lambdas fangen über die
  Captures der äußeren.
- *Lambdas* (§8.2): `(n: int): int => n + 1`, `x => x * 3`, nachlaufender Block mit `it` oder
  benannten Parametern; Parametertypen geschrieben oder aus dem erwarteten Funktionstyp, sonst
  `LYS-SEM0045`; Ergebnis geschrieben, erwartet oder aus dem Wert des Rumpfs (ein `return` in
  einem Lambda ohne bekanntes Ergebnis verlangt den Typ). Lokale `fn` (§8.6): ihr Name ist in
  ihrem Rumpf das Objekt selbst (Lokale 0) — so ruft sie sich.
- *Aufruf* über einen Wert: `f(a)` auf einer Bindung, einem Feld, jedem Ausdruck vom
  Funktionstyp. Funktionswerte werden nicht verglichen (`LYS-SEM0059`).

**S3e, Ergebnis.** Wie präzisiert, in zwei Teilen (Lambdas, Captures, lokale `fn`, Aufruf über
Werte; dann nachlaufende Blöcke, gebundene Methoden, statische Funktionen und Felder als
Funktionswerte). Der erste stille Lauf von 03 Leer macht keine Funktion bleibend: was er an
Lambdas und Thunks anlegt, nimmt er zurück. Ein S2-Pin, der `run { 7 }` als Fehler festhielt,
fiel mit seiner Regel. 134 Tests, 75 Konformanzfälle.

**S3f, präzisiert (Entwurf).** Interfaces nach Lyric 5 05 §1–§6, §9–§11, soweit sie keine
Generics brauchen (`Self`, statische Member, assoziierte Typen, generische Member und `extend`,
Objektsicherheit mit S3g; Operator-Interfaces und Synthese mit S3h).

- *Darstellung.* Ein Interface-Wert ist eine Referenz auf ein Objekt: Structs, Klassen und Enums
  mit Nutzlast sind es schon (geteilt, nicht kopiert — Abweichung 05 aus 03); ein Skalar, ein
  `string`, ein Enum ohne Nutzlast wird beim Übergang in ein Box-Objekt eines VM-Typs je
  eingebautem Typ gelegt. Ein Kind-Wert ist so ohne Umbau ein Wert seiner Eltern (§11).
- *Dispatch.* Jede Interface-Methode des Programms bekommt eine Slot-Nummer; jede `TypeDesc`
  trägt eine Tabelle Slot → Funktion (−1: nicht konform) und die Programmtyp-Nummer für `is`.
  `call.i` (neu: Slot, Basen) liest den Empfänger an der Ref-Basis und ruft die Funktion seiner
  Tabelle. Ein Default wird einmal übersetzt, mit `this` als Interface-Wert (§2 Regel 3: ein
  Aufruf auf `this` dispatcht erneut); für eine Box ruft ein Thunk die Methode mit dem
  ausgepackten Wert. Das Bytecode-Format bekommt die Tabellen (Formatversion steigt).
- *Konformanz* in der Liste von Struct, Klasse, Enum und in `extend T :: [I] { … }`; `extend T`
  auch auf eingebauten Typen (Methoden auf `int`, `string`). Jedes abstrakte Member der Kette
  mit exakter Signatur (`LYS-SEM0020`, `LYS-SEM0042`); Eltern, Defaults, ein eigenes Member
  gewinnt; zwei Defaults eines Namens entscheidet der Typ (`LYS-SEM0043`).
- *`Any`, `is`, Typ-Muster, `sealed`* (§9–§10): `x is T` vergleicht die Programmtyp-Nummer bzw.
  sucht in der Tabelle, mit Eingrenzung (Auspacken bei Boxen); Typ-Muster `c: Circle` im
  `match`; ein `sealed interface` macht die Abdeckung über seine Konformer geschlossen.
- *Delegation* `by` (§5): Weiterleitungsfunktionen je nicht selbst geschriebenem Member.

**S3f, Ergebnis.** Wie präzisiert, in vier Stufen (Interfaces und `call.i`; Boxen und `extend`
auf eingebauten Typen; `Any`, `is`, Typ-Muster, `sealed`; `by`). Eine Kontrolle der Boxen blieb
zuerst grün, weil der richtige Wert zufällig im Skalarregister an der Basis lag; der Test ruft
jetzt gespeicherte Interface-Werte nach anderer Arbeit. 142 Tests, 82 Konformanzfälle.

**S3g, präzisiert (Entwurf).** Generics nach Lyric 5 03 §9 und 11 Gen.

- *Prüfung einmal* (§9.1 Regel 1): ein generischer Rumpf wird an der Deklaration geprüft, `T`
  undurchsichtig (`Ty.Param`), seine Member nur aus den Constraints; der getypte Baum trägt
  `Ty.Param` und Constraint-Aufrufe als eigene Knoten.
- *Instanzen* (11 Gen): je Funktion bzw. Typ eine Kopie je **Form** der Typargumente — eine
  geteilte für alle Referenztypen (Strings eingeschlossen), je eine für `int`, `float`, `bool`,
  `char` (und je Enum ohne Nutzlast, Tupel- und Optional-Form, deren Slots sich unterscheiden).
  Eine Kopie entsteht durch Ersetzen im getypten Baum (ein Lauf über alle Knoten).
- *Deskriptor* (11 Gen): die geteilte Kopie nimmt je Typparameter einen versteckten
  Referenzparameter, den Deskriptor des Typarguments (eine `TypeDesc`-Referenz: Familie,
  Tabelle). `load.t` lädt ihn, `call.d` (neu: Slot, Basen) ruft über seine Tabelle — so auch auf
  einem `string`, der selbst keine Tabelle trägt. In einer skalaren Kopie ist der Typ bekannt,
  der Constraint-Aufruf ein direkter `call`.
- *Inferenz am Aufruf* (§9.2): Argumente binden, dann der erwartete Typ; geschriebene
  Typargumente zuerst; was offen bleibt, `LYS-SEM0060`; Anzahl `LYS-SEM0026`, Constraint
  `LYS-SEM0028`; Kette unendlicher Instanzen `LYS-SEM0197`.
- *Generische Typen*: `struct Pair<A, B>`, `class Box<T>`, `enum Opt<T>` mit Layout je Form;
  `Self` und statische Member in Interfaces, Objektsicherheit (§7) mit ihnen.
- Teile: g1 generische Funktionen (Inferenz, Constraints, Kopien, Deskriptoren); g2 generische
  Typen; g3 `Self`, Statics, Objektsicherheit; Bytecode-Goldtests der Kopien.

*S3g, g1 Ergebnis:* generische Funktionen wie präzisiert, noch ohne Deskriptor (die geteilte
Kopie ruft Constraint-Member über die Tabelle des Werts — alle geteilten Typen sind
VM-Objekte); ein `string` bekommt eine eigene Kopie wie die Skalare (sein Wert trägt keine
Tabelle; Abweichung von 11 Gen, bis der Deskriptor kommt). Eine generische Funktion als Wert
und geschriebene Typargumente am Aufruf kommen mit g2/g3.

*g2, Entwurf:* ein generischer Typ ist eine Schablone, deren Eintrag zugleich die Instanz mit
den eigenen Parametern ist; `Pair<int, string>` legt einen Eintrag je Argumentliste an (Felder,
Varianten ersetzt; Instanz und Schablone merken sich Schablone und Argumente). Methoden sind
Schablonen mit den Parametern des Typs; ein Aufruf auf einer Instanz ist ein `CallGeneric`,
die Tabelle einer Instanz entsteht in der Kopierphase. Der Ersatz kennt Instanzen: in
`Named(Instanz mit Parametern)` werden die Argumente ersetzt. Ein Initialisierer ohne
Typargumente bindet sie aus den Feldwerten, `.None` aus dem erwarteten Typ.

**S3g, Ergebnis.** g1 generische Funktionen, g2 generische Typen, g3 geschriebene Typargumente am
Aufruf (`f<int>(x)`, C#s Regel gegen die Mehrdeutigkeit mit `<`). *Neu zugeschnitten:* `Self`,
statische Member über einen Typparameter (`T.make()`), assoziierte Typen, Objektsicherheit und
eine generische Funktion als Wert brauchen den Deskriptor — in der geteilten Kopie steht kein
Empfänger, der die Tabelle trägt — und gehen mit ihm in **S3i**. 148 Tests, 85 Konformanzfälle.

**S3h, präzisiert (Entwurf).** Die Literal-Protokolle (`From…Literal`) brauchen statische
Member und gehen mit dem Deskriptor nach **S3i**; S3h nimmt:

- *h1 Gleichheit* (03 Eq, Lyric 5 05 §14 Regeln 2–3): `==`/`!=` auf Structs, Enums (Variante,
  dann Nutzlast), Tupeln und Optionals, wenn jeder Teil vergleichbar ist — ohne Liste; je Typ
  eine synthetische Funktion (rekursive Typen rufen sie wieder). Klassen nur mit `:: Identity`
  (Referenzgleichheit, `same`); sonst `LYS-SEM0059` mit dem Teil, der nicht vergleichbar ist.
  `Identity` ist wie `Any` ein Name des Prelude. `Hashable` mit den Sammlungen (S7).
- *h2 Druckform* (Lyric 5 05 §14 Regel 2): `Debug` ungefragt — `P { x = 1, y = "a" }`,
  `E.B(3)`, `E.R { w = 4 }`, `E.A`, `(1, "a")`, ein Optional als sein Wert oder `null`, ein
  String in Anführungszeichen, ein `char` in einfachen —; `{x}` und `println(x)` nehmen sie für
  alles außer den Skalaren und Strings (Display mit den Prelude-Interfaces, S7).
- *h3 `with`* (Lyric 5 03 §2.5): Kopie eines Structs mit ersetzten Feldern, alte Werte rechts,
  Pfade `with { to.x = 9 }`; auf Klassen und Tupeln `LYS-SEM0116`.

**S3h, Ergebnis.** h1–h3 wie präzisiert. Ein Struct ist in Script geteilt und unveränderlich,
`with` baut deshalb jeden Struct neu, den ein Pfad berührt (ein Objekt je Struct, nicht je
Feld); ein Pfad nach dem Ersetzen seines ganzen Feldes ändert den neuen Wert, wie Lyric 5s
Speicherungen in die Kopie. Ziel zuerst, dann die Werte in Schreibreihenfolge. Die Druckform
eines Interface-Werts (`<I>`) und eines Funktionswerts (`<fn>`) ist ein Platzhalter bis zum
Deskriptor (**S3i**). Der Bytecode-Cache verdeckte eine Kontrolle (gleiche Version, anderer
Compiler) — offener Punkt P11. 158 Tests, 92 Konformanzfälle.

**S3i, präzisiert (Entwurf).** Erst der Deskriptor nach 11 Gen (der .NET-Weg), dann was auf ihn
gewartet hat:

- *i1 Deskriptoren als Werte.* Ein `TypeDesc` trägt seine Typargumente als Deskriptoren
  (`args`); ein Deskriptor ist ein Wert der VM. `load.t` legt den eines Programmtyps in ein
  Referenzregister. Eine geteilte Kopie einer generischen Funktion bekommt je Typparameter einen
  versteckten Referenzparameter, den der Aufrufer statisch füllt oder aus seinem eigenen
  weiterreicht. Eine Methode eines generischen Typs liest die Argumente vom Deskriptor ihres
  Empfängers (`desc.of`), denn über `call.i` kennt der Aufrufer sie nicht — wie .NET, das sie
  über die MethodTable des `this` findet. Ein Objekt, das eine geteilte Kopie baut
  (`Pair<T> { … }`), bekommt seinen genauen Typ: `inst.t` interniert `Pair<Foo>` zur Laufzeit
  (Schablone und Argumente, Layout und Tabelle der geteilten Form), `new` nimmt den Deskriptor
  dann aus einem Register. Funktions-, Tupel- und Optionaltypen haben Deskriptoren nach Art und
  Bestandteilen (Arrays mit S7). `x is T` in einer Kopie prüft gegen den Deskriptor. Die
  Druckform eines Interface-Werts und eines Werts vom Typ `T` ist die seines Werts: die
  Druckfunktion steht in jeder Tabelle an einem festen Slot.
- *i2 `Self` und statische Member* (Lyric 5 05 §7): `Self` in Interfaces und Typen; statische
  Member eines Interfaces, `static fn parse(s: string): Self`, `static let zero: Self`, erreicht
  über einen Typparameter, `T.parse(s)`. Eine eigene Kopie ruft direkt, eine geteilte über die
  statische Tabelle des Deskriptors. Statische Defaults. Ein Interface mit `Self` über den
  Empfänger hinaus, mit statischem oder generischem Member, ist nur Constraint (`LYS-SEM0126`).
- *i3 assoziierte Typen* (§8 Regeln 1–7): `type Item;`, `Self.Item`, die Antwort im Typ oder im
  Block, der Pfad `T.Item`, die Fixierung `Iterator<Item = int>`, die Wertform.
- *i4 eine generische Funktion als Wert*: eine eigene Kopie direkt, eine geteilte als Closure,
  die die Deskriptoren hält.
- *i5 Literal-Protokolle* (03 Lit): `FromIntLiteral`, `FromFloatLiteral`, `FromStringLiteral`,
  `FromBoolLiteral`, `FromNullLiteral` als Prelude-Interfaces mit
  `static fn from…Literal(v): Self`; ein Literal an einer Stelle, deren Typ konformiert, ruft sie,
  eine Variable nie. `FromArrayLiteral` und `FromMapLiteral` mit S7.
- *i6 generische Extend-Blöcke* (§13 Regeln 1–5): bedingte Konformanz, Kohärenz. Die Blöcke auf
  eingebauten Konstruktoren und die Blanket-Blöcke (Regeln 6–9) mit S7, wo die std sie braucht.

Je Teil Konformanzfälle in 03 und 05; `typeOf` selbst kommt mit `reflect` (S10), sein Prüfstein
`typeOf([1, 2])` mit S7 — S3i liefert die Deskriptoren, die beide lesen.

**S3i i1, Ergebnis.** Die Probe vorher: `mk(Foo { }) is Pair<Foo>` war `false` — die geteilte
Kopie baute `Pair<Any>`, ein Fehler seit S3g. Jetzt hat jeder Typ einen Deskriptor (ein
Interface und ein Enum mit Nutzlast eigene, das Enum mit seinen Varianten verknüpft; Funktions-,
Tupel- und Optionaltypen nach Bedarf); sieben Ops, Bytecode-Format 3. Eine Kopie, deren Lambda
`T` braucht, kennt den Deskriptor noch nicht (die Closure müsste ihn halten) — mit i4. 164
Tests, 93 Konformanzfälle.

**S3i, Ergebnis.** i1 Deskriptoren, i1b Druckform über einen festen Slot (`instantiate` bis
zum Fixpunkt), i2 `Self` und statische Member samt `static let` (eifrig vor den Anweisungen des
Skripts, Lyric 5 04 §1 Regel 2), i3 assoziierte Typen (Antworten, Defaults, Schranken, Pfade,
Fixierungen, Wertform; ein von ihnen eingeschränkter Parameter bekommt je Typ eine eigene Kopie,
da die Slots einer Antwort je Typ verschieden sind), i4 generische Funktion als Wert und Lambdas
geteilter Kopien mit deren Deskriptoren, i5 Literal-Protokolle als Prelude in Lyric-Script
(Member nach Art benannt), i6 generische Extend-Blöcke mit bedingter Konformanz und Kohärenz.
Drei Fehler seit S3g behoben (geteilte Kopie baute `Pair<Any>`; weitergereichtes eingeschränktes
`T` gab SEM0028; Lambda einer geteilten Kopie löschte `T`). Mit S7: Konstanten generischer
Typen, Blöcke auf einer Instanz, auf eingebauten Konstruktoren und Blanket-Blöcke, ein Name je
Interface getrennt implementiert (05 §3 Regel 4). Beim Abgleich der Bereichsdokumente gegen den Code
fehlte 05 D2/D3 eine Uhr: zwei Defaults eines Namens nahmen still den ersten — jetzt
`LYS-SEM0043`, dazu der qualifizierte Aufruf `I.m(x)`. 191 Tests, 115 Konformanzfälle.

## S4 — Slices (Plan, Entwurf 2026-10-29)

Ziel aus der Meilensteintabelle: Fehler und Kontrolle — VM-Ausnahmen, erschlossene Fehlermengen,
geprüftes `throws`, `try?`/`try!`/`try … catch`, `catch (e in […])`, `defer`/`using`,
`loop`/`break value`, `never` (05). Grundlage Lyric 5 06 (gepinnt 38ea610e) mit Scripts
Abweichungen 05 Th, K, K7 (erschlossene statt deklarierte Mengen, `try` wirkungslos). Der Parser
kennt `throw`/`try`/`defer`/`catch` noch nicht; S4 ist ganz neu. Spec-first in den Kapiteln 06
und 07 des Deltas.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S4a Werfen und Fehlerpfad** | `throw e` (Anweisung und Ausdruck vom Typ `never`); in der VM verlässt ein Fehler jeden Rahmen wie eine Rückkehr ohne Wert (06 §5 R1), Handler-Tabelle je Funktion; der `try`-Block mit Klauseln als Typtests über den Deskriptor (`is.t`/`is.i`/`is.d`, 06 §4 R7); ungefangen aus `main`: `error:` mit `caused by:`/`suppressed:`, Exit 1 (§5 R3); Paniken bleiben 101 und unfangbar | Fehlerbeispiele; Exit 1/101 |
| **S4b Der Datensatz eines Fehlers** | wo er zuerst geworfen wurde, `e.backtrace()` an der Bindung einer Klausel (06 §4 R4, Lyric 5 M5-3); `throw e` der eigenen Bindung in ihrer Klausel ist derselbe Fehler und behält ihn, jeder andere Wurf beginnt einen neuen. `Error` und `Exception` kamen schon mit S4a; `e.suppressed()` ist ein `Error[]` und kommt mit den Arrays (S7), das Anhängen mit S4e | Konformanzfälle |
| **S4c Fehlermengen** | je Funktion erschlossen (Fixpunkt über den Aufrufgraphen); geschriebenes `throws [A, B]` als geprüfter Vertrag; Teilmengenregel nur bei deklariertem Interface-Member; Funktionswerte, Host und native Module werfen `Error` (05 K); Lint `unmarked-throw` | Fehler am Vertrag |
| **S4d Ausdrucksformen und Klauselregeln** | `try?` (nicht abgeflacht), `try!` (Panik `RT0010`), `try e catch (x: A) v` (06 §6); `catch (e in [A, B])`, Regeln E9 (kein Typ doppelt, unerreichbare Klausel, Catch-all zuletzt), `catch (e)` trägt die Menge (K7), präzises Weiterwerfen | Konformanzfälle |
| **S4e `defer` und `using`** | `defer` statisch auf jeden Ausgang gelegt, auf dem Fehlerpfad als Catch-all-Bereich, LIFO; wirft er unterwegs, gewinnt der erste Fehler, der zweite hängt als unterdrückt an (§5 R4–R5); `using let` für `Closeable` (§7) | Reihenfolge-Fälle |
| **S4f Kontrolle und `never`** | `loop`/`break value` und Labels prüfen (Codes 0101/0102), `do-while`; `never` passt überall und endet nur seinen Pfad, nur als Rückgabetyp schreibbar (§9, `LYS-SEM0145`); `panic`, `assert { }`, `unreachable`, `todo` im Prelude | Konformanzfälle |
| **Abschluss** | STATUS, PR, CI, Merge, Tag `s4-complete` | Fehlerbeispiele in der CI |

Reihenfolge: a vor b (das Werfen braucht noch keine Hierarchie, die Klauseln testen Typen), b vor
c–d, e nach a, f unabhängig.

**S4a, Ergebnis (2026-10-29).** `throw e` als Anweisung und als Ausdruck vom Typ `never`; `never`
passt jetzt in `fit` zu jedem Typ, also auch rechts von `??` und als Rumpf eines Lambdas. Der
`try`-Block mit getypten Klauseln und der Klausel ohne Typ; eine Klausel testet wie ein
Typmuster (`typeTest`, `heldAs`) und bindet den Fehler als ihren Typ. In der VM die Op `throw`
und eine Bereichstabelle je Funktion, innerste zuerst (Bytecode-Format 4; im Text-Assembler die
Zeile `catch @von, @bis, @handler, rN`); ein Fehler verlässt Rahmen um Rahmen bis zum ersten
Bereich, der ihn abdeckt — beim Aufrufer am Aufruf. Ungefangen fragt die VM im selben Lauf
`message()` und `cause()` (die Kette bis 64, ein Zyklus endet dort; wirft `message()`, nennt
der Typ den Fehler) und endet mit `Outcome.Error`; die CLI druckt `error:`, `  caused by:` und
die Rahmen, Exit 1. `Error` und `Exception` stehen als Lyric-Script-Quelle im Prelude (aus S4b
vorgezogen), dazu `LYS-SEM0030` und `LYS-SEM0036` (ein Block ohne Klausel, wie Lyric 5). Die
Zuweisungsanalyse: eine Klausel kennt nur, was vor dem `try` zugewiesen war. Der Runner kann
Lyric 5s `stderr:`. Nebenbei behoben: eine Kopie an einem Skalar gab ihn einem
Interface-Parameter als Referenz weiter (seit S3g, `f<T :: [Show]>(x: T) = describe(x)` mit
`int`: fehlerhafter Bytecode) — jetzt eine Box wie bei `fit`. 208 Tests, 123 Konformanzfälle.

**S4b, Ergebnis (2026-10-29).** Ein Fehler trägt seinen Datensatz: die Rahmen seines ersten
Wurfs als Funktionen und Instruktionen (`ErrorRecord`, ein Wert der VM), gemacht bei jedem
`throw`, als Text erst auf Nachfrage (Native `error.trace`). Ein Bereich bekommt ein zweites
Register für ihn; die neue Op `rethrow` wirft mit dem Datensatz weiter — `throw e` der eigenen
Bindung in ihrer Klausel und der Weiterwurf, wenn keine Klausel nimmt; jeder andere Wurf
beginnt einen neuen. `e.backtrace()` an der Bindung gibt ein `?Backtrace` des Prelude (`show()`
die Rahmen in der Spurform `    at <function> (line <n>)`), nur an der Bindung selbst
(`LYS-SEM0012` sonst), ein eigenes Member des Typs geht vor. Der Bericht zeigt die Rahmen des
Datensatzes, also den ersten Wurfort. Bytecode-Format 5. `e.suppressed()` kommt mit den Arrays
(S7), das Anhängen mit S4e. 214 Tests, 126 Konformanzfälle.

**S4c, Ergebnis (2026-10-29).** Die Mengen werden nach dem Prüfen der Rümpfe in einem eigenen
Lauf über den getypten Baum erschlossen (`throws.lyr`): je Funktion die Typen ihrer `throw`s und
die Mengen ihrer Aufrufe, weniger was die Klauseln nehmen, in Runden bis kein Satz mehr wächst
(Rekursion). Ein Funktionswert wirft alles (02 K2); ein Interface-Member wirft, was es schreibt,
sonst die Vereinigung der Mengen seiner Implementierungen im Skript (entschieden beim Bau: 05 K
nennt nur Funktionswerte, Host und native Module `Error`; mit „alles“ bräche schon
`e.message()` jeden Vertrag — offener Punkt P14). Der Weiterwurf der Bindung trägt, was die
Klausel erreichte (K7, präzises Weiterwerfen); eine generische Menge steht in den Begriffen des
Aufrufs. Ein geschriebenes `throws` ist Vertrag (`LYS-SEM0034` am `throws`, mit Typ und Zeile
jedes Verstoßes), die Teilmengenregel für Implementierungen eines Members mit `throws`
(`LYS-SEM0042`), `LYS-SEM0137`, `LYS-PAR0049`. Die Marke `try e` wird geparst und ändert nichts;
der Lint `unmarked-throw` kommt mit den Lints (S11). Neu in `typed.lyr`: Kinder-Läufe über den
getypten Baum (`exprsIn`, `stmtsIn`, …). 222 Tests, 133 Konformanzfälle.

**S4d, Ergebnis (2026-10-29).** Die Ausdrucksformen ohne neue VM-Mechanik: `try?`, `try!` und
`try e catch (x: A) v` werden zum Block mit Ergebnis-Lokaler um das vorhandene `TStmt.Try`
gesenkt. `try?` ist nicht abgeflacht (`??int`), über `void` nur als Anweisung (`LYS-SEM0140`);
`try!` panisch mit `LYS-RT0010` und der Meldung des Fehlers (neue Op `panic.c` mit Code,
Format 6 — S4f braucht sie für `panic`/`assert`/…); die Teile der Ausdrucksform vereinigen sich
wie die Arme eines `match`; eine Klausel gehört zum nächsten `try` links. Die Regeln zwischen
Klauseln (`LYS-SEM0035`, `LYS-SEM0141`, `LYS-SEM0142`) teilen Block- und Ausdrucksform über
einen gemeinsamen Klauselkopf; die Mengenklausel `catch (e in [A, B])`. K7: ein `match (e)` über
die Bindung einer Mengen- oder typlosen Klausel deckt die erreichende Menge — die Prüfung wartet
bis nach der Inferenz (`LYS-SEM0050` nennt den fehlenden Typ). Abweichung, entschieden beim
Bau: die Bindung bleibt ein `Error`, auch wo nur ein Typ ankommt (Lyric 5 M5-6), da die Mengen
erst nach den Rümpfen feststehen. `LYS-PAR0050`/`PAR0051` im Parser. 229 Tests, 145
Konformanzfälle.

**S4e, Ergebnis (2026-10-29).** `defer` und `using let` werden im Checker zu `TStmt.Finally`
gesenkt: der Rest des Gültigkeitsbereichs ist die Region des `defer`, auch in Wertblöcken. Der
Codegen legt den `defer` auf jeden Ausgang: am Ende, auf dem Fehlerpfad im Handler (unter einer
eigenen Region, deren Fehler mit der neuen Op `suppress` an den Datensatz des ersten gehen; dann
`rethrow`), und bei `return`/`break`/`continue` als Kopie — die Region bekommt dort eine Lücke,
damit die Kopie unter den äußeren Regionen läuft, nicht unter der eigenen (06 §5 R4); der Wert
eines `return` liegt vorher in eigenen Registern. Der Bericht nennt `  suppressed:` (Format 7).
`using` bindet ein `Closeable` des Prelude (`LYS-SEM0143`, `LYS-PAR0052`); ein fallengelassenes
`Closeable` warnt (`LYS-SEM0144`, die `let`-Hälfte mit den Lints S11). Ein Sprung aus einem
`defer`-Rumpf (`return`, `break`/`continue` nach außen) ist abgelehnt (`LYS-SEM0904`, eigener
Code; Lyric 5 sagt nichts — offener Punkt P15). 238 Tests, 153 Konformanzfälle.

**S4f, Ergebnis (2026-10-29).** Labels werden jetzt geparst — vor `loop`, `while`, `do` und
`for`, vor einem `loop` auch mitten im Ausdruck; der Parser führt die Labels der umgebenden
Schleifen, damit nach `break` ein Name das Label ist, wo eine Schleife es trägt, sonst der
Anfang des Werts. `TStmt.Break`/`Continue` tragen, wie viele Schleifen nach außen ihr Ziel steht;
`LYS-SEM0101`, `LYS-SEM0102`, `LYS-SEM0103` (Warnung). `do { … } while (c)` mit eigenem
`TStmt.DoWhile` (`continue` zum Test). `never` nur als Rückgabetyp (`LYS-SEM0145`, auch im
Funktionstyp das Ergebnis), eine `never`-Funktion kehrt nicht zurück (`LYS-SEM0146`,
`LYS-SEM0017`); ein `return` dessen, was nicht zurückkehrt, erzeugt kein `ret` (vorher
fehlerhafter Bytecode bei `fn f(): int = todo()`). `panic`, `assert { }`, `unreachable`, `todo`
als Built-ins auf `TExpr.Panic` (RT0008/0011/0012/0013); `assert` steht an der Stelle, zitiert
die Bedingung aus dem Quelltext (den der Parser jetzt im Modul hält) und baut die Meldung nur
beim Fehlschlag. Der Fall aus Lyric 5s Beispiel (`ok || fail("why")` ist ein `bool`) fand eine Lücke: `never` als Operand — rechts von `&&`/`||` bestimmt die linke Seite den Typ, unter jedem anderen Operator ergibt das Ganze `never`; `println` eines `never` ebenso. 245 Tests, 165 Konformanzfälle.

**S4, Abschluss (2026-10-29).** Abgleich der Bereichszeilen 05 E3–E12, K, K7, Th, Pn gegen den
Code: gebaut, oder mit Uhr — Task-Ergebnisse tragen den Fehler mit S6 (E10); `e.suppressed()`
(ein `Error[]`), `Result<T, E>` als Bibliothekstyp, Iteratoren ohne Fehlertyp und das Schließen
eines `Closeable`-Iterators durch `for` (E7) mit S7; `.Error` an der Host-Grenze mit S8 (E6,
01 S11); der Lint `unmarked-throw` und die `let`-Hälfte von `LYS-SEM0144` mit den Lints (S11).
Abweichungen gegenüber Lyric 5, im Delta-Kapitel 06 geführt: erschlossene Mengen samt
Interface-Member ohne `throws` (P14), die Bindung einer typlosen Klausel bleibt `Error` (M5-6),
der Sprung aus einem `defer` ist abgelehnt (P15), Rahmen immer im Bericht. Je Slice
Mutantenkontrollen mit vorher geschriebener Vorhersage. Verfehlt nur in S4a: die Vorsuche
`caught` und die Abwicklung rechnen beide `back.pc - 1`, ein Mutant auf der einen traf den Test
der anderen nicht (2 statt 3, dann 3 statt 2). Vor den Läufen geschärft, weil sie den Mutanten
sonst nicht gesehen hätten: je ein Test in S4b (Aufrufer-Rahmen), S4c (Fixpunkt) und S4e
(Wertblock).

## S5 — Slices (Plan, Entwurf 2026-10-29)

Ziel aus der Meilensteintabelle: Module und Pakete — Datei = Modul, Importe, Globale, Pfadregel,
Prelude, `lyric-script.toml`, Lock, Git und Pfad, Frontmatter-Abhängigkeiten, Rechteklassen aus
Importen (07). Grundlage: Lyric 5 04 und 15 (gepinnt 38ea610e), Scripts Abweichungen 07 Top, Path,
Dep, Man, V1–V7, 02 V und 01 S1–S4. Bisher ist ein Skript eine Datei; S5 ist Lader,
Namensauflösung über Dateien, Projekt und Abhängigkeiten.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S5a Module einer Wurzel** | Datei = Modul, Name aus dem Pfad unter dem Ordner des Einstiegs ohne Präfix (Path); Importe selektiv/qualifiziert/Alias, `pub import`, kein Glob (V3); `private` an Funktionen, `pub`/`internal` angenommen (02 V); Modul-`let`/`var` vor dem Code des Einstiegs in Abhängigkeitsreihenfolge, Zyklus Fehler (V5); nur der Einstieg führt Anweisungen aus, die anderen ein Lint (Top); `RES0001/0003/0004/0005/0009`, ungenutzter Import (`SEM0072`); ein Bytecode-Modul fürs ganze Programm, Cache-Schlüssel über alle Quellen | Mehrdatei-Fälle (Runner: Verzeichnisfälle) |
| **S5a2 Typen über Module, Namensräume, Einstieg** | aus S5a geteilt (2026-10-29): ein Typ über sein Modul im Initialisierer (`util.Point { … }`) und generisch (`util.Box<int>`); `private` an Typen und Mitgliedern (Lyric 5 §3 R6–R7); `RES0011`, `RES0012`, Verdecken des Prelude (`SEM0153`); `fn main` als Einstieg eines Moduls ohne Anweisungen, beides „zwei Einstiege“ (Top); der Pfad nennt seine Datei genau, Groß-/Kleinschreibung auch auf Windows (Lyric 5 §2 R4); die Spurform mit der Datei (06 R3) | Mehrdatei-Fälle |
| **S5b Manifest** | `lyric-script.toml` (`[package]` `name`, `version`, `edition`, `toolchain`; `[dependencies]` mit `path`); mit Manifest Lyric 5s Pfadregel (Paketname vorn, `src/`, `src/lib.lyr` Wurzelmodul, `src/main.lyr` Einstieg); nur Deklariertes importierbar (`RES0014`); `PKG`-Codes | Paketfälle mit Pfad-Abhängigkeit |
| **S5c Git und Lock** | Git-Abhängigkeiten (`tag`/`branch`/`rev`), normalisierte URL, Nutzer-Cache, MVS über Versionslinien, `[override]`, Zyklus `PKG0010`; `lyric-script.lock` mit Commit und Inhalts-Hash, `--locked`, `--offline`, `lyric-script update` | Fälle mit lokalen Repositories (`repos/<name>/<version>`), nie Netz |
| **S5d Frontmatter-Abhängigkeiten** | der `---`-Kopf eines Einzelskripts mit der Abhängigkeits-Teilmenge des Manifests, beim ersten Lauf aufgelöst, nach dem Hash des Kopfs gecacht; `lyric-script lock tool.lyrs` → `tool.lyrs.lock` | Einzelskript mit Kopf |
| **S5e Rechteklassen aus Importen** | Rechte je Modul aus den Importen abgeleitet, im Bytecode vermerkt, beim Laden geprüft (`CAP0001`, alle auf einmal mit Zeile); `--allow`/`-A`, einmalige Abfrage vor dem Start am Terminal (01 S1, S4); `std` kommt mit S7 — die Mechanik jetzt, eine Testtabelle steht für `std` | Rechte-Fälle |
| **Abschluss** | STATUS, PR, CI, Merge, Tag `s5-complete`; Bereichszeilen gegen den Code | Beispielprojekt in der CI |

Reihenfolge: a vor a2 vor b vor c; d nach c (teilt den Auflöser); e nach a2.

**S5a, Ergebnis (2026-10-29).** Spans und Diagnosen tragen ihre Datei (0 der Einstieg, −1 das
Prelude). Der Prüfer registriert die Deklarationen eines importierten Moduls unter
`<pfad>::<name>` und schlägt jeden Namen über die Sicht des aktuellen Moduls nach, so dass ein
importiertes Modul die Namen des Einstiegs nicht sieht (`SEM0002`). Die drei Importformen und
`pub import`; `private` an Funktionen, beim Import und beim Aufruf über das Modul (`RES0009`);
ein Name zweimal gebunden (`RES0001`, die Deklaration behält ihn); ein Name, den das Modul nicht
hat (`RES0004`); der ungenutzte Import (`SEM0072`) in Schreibreihenfolge, ein schon abgelehnter
nicht noch einmal. Nur der Einstieg führt Anweisungen aus: die `let`/`var` importierter Module
sind Globale, vor dem Code des Einstiegs in Abhängigkeitsreihenfolge gefüllt, andere Anweisungen
warnen (`SEM0905`, Tops Lint). Die CLI liest den Einstieg und alle erreichbaren Module (`a.b` →
`a/b.lyrs` unter dem Ordner des Einstiegs, `RES0003`), ordnet sie in Tiefensuche (`RES0005` mit
dem Kreis), meldet je Datei und schlüsselt den Cache über Namen und Texte aller Dateien; ein
Skript ohne `import` behält den Schlüssel seines Textes und wird vor dem Cache nicht geparst.
`checkModule(entry, imported = [])` und `parse(source, file = 0)` sind der eine Eingang für
Tests und CLI. Gefunden: drei Schleifen über `Map.keys()` — `SEM0042` aus S4c, die Self-Kopien
und die Zeugen der Instanzen —; Lyric 5s Map liefert bis etwa acht Einträge die
Einfügereihenfolge, darüber eine je Prozess neue, also waren Meldungen und Bytecode bei großen
Typen je Lauf anders geordnet; jetzt nach Slot. Spec 04 Regeln 1–9 mit 14 Ordnerfällen (der
Runner nimmt einen Ordner mit `main.lyrs` als einen Fall), alle rot gegen S4 und grün gegen
S5a; Tests 245 → 256, Fälle 165 → 179. Mutanten mit vorher geschriebener Vorhersage: im ersten
Lauf trafen 3 von 4 — die Reihenfolge der ungenutzten Importe sah ein Test mit vier Einträgen
nicht; auf ein Dutzend geschärft, dann trafen beide Reihenfolge-Mutanten, der alte
`keys()`-Weg von `SEM0042` eingeschlossen; die übrigen fünf wie vorhergesagt.

**S5a2, Ergebnis (2026-10-29).** Der Einstieg ist ein Modul wie jedes: seine Deklarationen unter
`::<name>`, nur das Prelude bar; so verdeckt ein Name eines Moduls den des Prelude mit Warnung
(`SEM0153`), statt mit ihm zu kollidieren, und ein eingebauter Typname ist keiner Deklaration
(`RES0011`, jetzt auch für Funktionen und Bindungen). Ein Typ über sein Modul — `util.Point { … }`,
`util.Box<int>`, `util.Shape.Rect { … }`, `util.Shape.Dot`, `util.Counter.start()` —; `private`
an Typen, Feldern und Methoden: ein Typ merkt sich sein Modul und die Namen seiner privaten
Mitglieder, jede Zugriffsstelle fragt `mayName`, Initialisierer und `with` fragen `mayBuild`
(Lyric 5 §3 R6–R7). Mitglieder ohne Wort sind jetzt öffentlich wie Deklarationen (vorher las
der Parser nur `pub`). Der Lader prüft jeden Pfadteil gegen das Verzeichnis (exakte Schreibung
auch auf Windows/macOS, `RES0003`) und gibt jedem Modul seine Untermodule mit (`RES0012`).
`fn main` ist der Einstieg eines Skripts ohne Anweisungen, sein `int` der Exit-Code; beides ist
„zwei Einstiege“ (`SEM0906`), eine andere Form `SEM0021`. Ein Rahmen eines importierten Moduls
nennt seine Datei, `at f (util/deep.lyrs:2)`; die Bytecode-Funktion trägt sie (Format 8), die
Rahmen des Einstiegs bleiben `(line n)` (P16). Gefunden: ein Lambda mit Ausdrucksrumpf ohne
Wert führte seinen Rumpf nie aus (`() => say()` rief `say` nicht), seit S3e — der Rumpf wurde
für ein `return` ohne Wert verworfen; dazu der Fall in 03. Spec 04 Regeln 10–15 und Regel 1
(exakte Namen), 06 Regel 3 (die Datei), 14 Regel 3 (Schlüssel über alle Dateien); 12 Fälle,
alle rot gegen S4. Tests 256 → 263, Fälle 179 → 192. Zwei Testerwartungen waren falsch, nicht
der Code: Importe werden vor den Funktionen gebunden (ihre Warnung steht vorn), und
`import x { y }` bindet `y`, nicht `x`. Mutanten (8, in zwei Läufen) alle wie vorhergesagt.

**S5b, Ergebnis (2026-10-29).** `lyric-script.toml` über `std.toml` gelesen (`src/package.lyr`):
`[package]` mit `name`, `version`, `edition` (`"1"`), `toolchain`, den beschreibenden Feldern;
`[dependencies]` mit `path`; Floats und Datumsangaben (`PKG0001`), fehlende oder falsche Felder
(`PKG0002`), Unbekanntes und die Registerform (`PKG0003`) an ihrer Zeile im Manifest; Git,
`[override]`, `include`/`exclude` (S5c) und `[lints]` (S11) als `NYI0001`. Der Lader zieht aus
der CLI nach `src/loader.lyr`: das nächste Manifest über einem Einstieg unter dessen `src/`
macht das Programm zu einem Paket, dann gilt Lyric 5s Pfadregel (`app.a.b` → `src/a/b.lyrs`,
`app` → `src/lib.lyrs`, kein `app.lib`); die Pakete über Pfad-Abhängigkeiten je einmal gelesen
(`PKG0004` für einen Ordner ohne das genannte Paket, `PKG0005` für zwei gleichen Namens), ein
Import nur aus dem eigenen und den deklarierten Paketen (`RES0014`); eine Toolchain unter der
verlangten endet mit 2 (`PKG0009`). `run`/`check` ohne Datei im Paketordner nehmen
`src/main.lyrs` (`CLI0005` ohne). `internal` hält eine Deklaration oder ein Mitglied im Paket
(07 V2), ohne Manifest öffentlich. Spec 15 Regeln 1–5 und zehn Paketfälle (der Runner baut sie
aus dem Ordner ohne Datei, `exit:` neben `error:` für Umgebungsfehler); gegen S4 alle rot, aber
nur weil ein Aufruf ohne Datei dort scheitert — die semantische Kontrolle sind die Mutanten,
erstmals mit Konformanzlauf, weil der Lader nur dort getestet ist: sechs auf einmal, alle sechs
wie vorhergesagt (Unit 265/267, Konformanz 196/202). Tests 263 → 267, Fälle 192 → 202.
Vorhersage verfehlt: in einer Probe meldete ein Programm mit `RES0014` nicht auch den
`internal`-Verstoß der zweiten Zeile — Ladefehler beenden vor dem Prüfer.

**S5c, geteilt (2026-10-29).** S5c ist der größte Slice von S5; er wird in drei Teile geschnitten,
je mit eigenem Ergebnis: **S5c1** Git-Abhängigkeiten (Revisionen, Normalform der URL, Nutzer-Cache,
`--offline`), **S5c2** die Lockdatei (Commit und Inhalts-Hash, `--locked`, `lyric-script update`),
**S5c3** Versionslinien und MVS, `[override]`, Paketzyklen (`PKG0010`), `include`/`exclude`.

**S5c1, Ergebnis (2026-10-29).** Eine Git-Abhängigkeit liest eine Revision: Tag, Branch, Commit
(`rev`, 7–64 Hex-Ziffern) oder den Branch, den `HEAD` nennt; die URL in ihrer Normalform
verglichen, gecacht und geklont. Der Lader klont ein Repository einmal bare in den Nutzer-Cache
(`<cache>/git/<schlüssel>`), holt nach, wo ein Branch verlangt ist oder die Revision fehlt, und
checkt jeden Commit einmal aus (`<cache>/src/<schlüssel>/<commit>`) — über `git` als Prozess
(`std.process`). Fehlende Revision, fehlendes Paket, ein Versions-Tag über einem anderen Manifest:
`PKG0006`; unerreichbar oder `--offline` ohne Cache: `PKG0007`, Exit 2; ein Paket aus Git nennt
seine Abhängigkeiten per Git (`PKG0004`). Ein Import einer Abhängigkeit, die nicht gelesen wurde,
schweigt (der Fehler steht am Manifest). Der Runner baut `repos/<name>/<version>/` zu
Git-Repositories (fester Autor, feste Zeit), ersetzt `{repos}` und gibt jedem Paketfall eine Kopie
und einen eigenen Cache; `option:` reicht Optionen durch. Spec 15 Regeln 6–7, acht Fälle, alle rot
gegen S5b. Ein Fall war vor den Mutanten zu weich (der Pfad zeigte ins Leere, PKG0004 auch ohne
die Regel) und wurde geschärft; danach trafen alle vier Mutanten wie vorhergesagt. Tests 267 →
269, Fälle 202 → 210.

**S5c2, Ergebnis (2026-10-29).** `lyric-script.lock` (`src/lock.lyr`): je gelesener Git-Revision
Name, Version, Repository, Revision wie verlangt, Commit und Inhalts-Hash (`h1:` + Base64 von
SHA-256 über die sortierten Zeilen `sha256  pfad` von Manifest, `src/**`, `README*`, `LICENSE*`;
Base64 selbst geschrieben, weil `std.encoding` berechnete Modulbindungen hat). Ein gelockter
Eintrag wird am gelockten Commit gelesen und sein Inhalt geprüft (`PKG0008`), ein kaputter Lock
abgelehnt (`PKG0001`), der Lock nur bei Änderung geschrieben, ohne Git gelöscht; `--locked`
verweigert jede Abweichung, ein fehlender Eintrag vor jedem Fetch (`PKG0011`); `update
[paket…]` liest neu (`CLI0006` für einen Namen ohne Git-Paket). Gefunden: `run` nahm den
Bytecode aus dem Cache, bevor die Fehler des Laders gemeldet waren (seit S5a) — ein Programm mit
Ladefehler lief; ebenso nahm die Abkürzung für Skripte ohne `import` auch in einem Paket mit
kaputtem Manifest den Cache. Beide geschlossen. Der Hash stimmte beim ersten Lauf mit einem
Python-Orakel; die Commits der Runner-Repositories sind durch festen Autor und feste Zeit
bestimmt — der Runner schaltet `core.fileMode` ab, sonst hängen sie am Dateisystem des Checkouts
(lokal `/mnt/c`: jede Datei ausführbar). Spec 15 Regeln 8–9, sieben Fälle (Runner: `update`).
Mutanten: im ersten Lauf überlebte die `--locked`-Frühprüfung — der Fall ohne Lock wird auch
von der Schlussprüfung gefangen; ein geschärfter Fall (Lock hält `geo`, das Manifest liest auch
`units`) misst sie jetzt, der Mutant fiel. Tests 269 → 271, Fälle 210 → 217.

**S5c3, Ergebnis (2026-10-29).** Der Lader liest jetzt zweiphasig: erst jede Quelle, die das
Programm verlangt — auch Versionen auf dem Weg —, jede Anfrage gemerkt; dann je Name eine
(`choose`): ein Override, sonst die größte Version einer Linie eines Repositories (MVS), sonst
`PKG0005`; die Anfragen erreichen danach das gewählte Paket, und eine Tiefensuche über die
gewählten meldet Zyklen mit ihrem Pfad (`PKG0010`). `[override] name = { path }` des
Wurzelmanifests ersetzt jede Anfrage des Namens, bevor etwas gelesen oder geholt wird.
`include`/`exclude` bestimmen den Inhalt eines Git-Pakets (Muster mit `*`, `?`, `**`, Ordner);
der Hash wird jetzt nach dem Lesen des Manifests gebildet, und ein Modul außerhalb des Inhalts
gibt es nicht (`RES0003`). `update` hebt einen Versions-Tag des Wurzelmanifests auf den neuesten
seiner Linie und schreibt ihn in seine Zeile. Spec 15 Regeln 10–12, sechs Fälle; sechs Mutanten in
einem Lauf, alle wie vorhergesagt. Eine Testerwartung war falsch (eine Override-Zeile um eins
verzählt). Tests 271 → 275, Fälle 217 → 223.

**S5d, Ergebnis (2026-10-29).** Der `---`-Kopf eines Einzelskripts ist die Teilmenge des
Manifests, die ein Skript nimmt — `[dependencies]`, `[override]`, `toolchain` in `[package]`, kein
Paketname (`PKG0003`) —, gelesen mit `readManifest(text, frontmatter = true)`; seine Fehler stehen
an den Zeilen des Skripts. Das Skript wird zur Wurzel eines Paketgraphen ohne eigenen Namen: seine
eigenen Module bleiben bei der Pfadregel, ein Import mit dem Namen einer Abhängigkeit vorn geht in
deren Paket. Aufgelöst beim ersten Lauf, gemerkt als Lock im Nutzer-Cache unter dem Hash des Kopfs
(`<cache>/scripts/<hash>.lock`), so dass ein bewegter Branch den nächsten Lauf nicht ändert;
`lyric-script lock tool.lyrs` schreibt `tool.lyrs.lock` daneben, das zuerst gelesen wird. Der
Runner baut auch einen Programmordner mit `repos/` aus einer Kopie. Spec 15 Regel 13, drei Fälle,
alle rot gegen S5c3; Mutanten wie vorhergesagt, nachdem ein eigener Mutant falsch gebaut war (die
Vorrangregel machte jeden Import pfadbasiert — kein Befund über die Tests). Fälle 223 → 226.

**S5e, Ergebnis (2026-10-29).** Rechte aus Importen (`src/rights.lyr`): die Klassen `file`, `net`,
`process`, `os`, `native`; der Lader vermerkt je Import eines Moduls einer Klasse das Recht mit
Pfad und Zeile, das Bytecode-Modul trägt sie (`Module.rights`, Format 9), so dass
ein Lauf aus dem Cache sie ebenso verlangt. Vor dem Start prüft `run`: `--allow file,net` (auch
`--allow=…`, wiederholbar) und `-A` geben; was fehlt, wird am Terminal einmal mit Herkunft
erfragt, sonst alles auf einmal als `CAP0001` gemeldet, Exit 2; `CLI0007` für ein Wort, das
keine Klasse ist. Die Tabelle für `std` steht vorläufig im Code (`std.fs` → `file`, `std.net`/
`std.http` → `net`, `std.process` → `process`, `std.os`/`std.time`/`std.random` → `os`); S7
legt sie mit `std` fest. Weil `std` bis dahin nicht importierbar ist, steht `LYRIC_SCRIPT_RIGHTS`
als Testtabelle für sie (kann Rechte nur verlangen, nie geben). Gefunden: ein Lyric-5-ICE bei
`(try? f()) ?? null` (lyriclang/lyric#624, umgangen); `eprint` ohne Zeilenende erschien am
Terminal erst nach der Antwort — die Frage steht jetzt auf eigener Zeile (über ein
Pseudo-Terminal geprüft). Spec 17 Regel 1, vier Fälle (Runner: `env:`, `stderr-has:`), alle rot
gegen S5d. Mutanten: ein eigener Mutant baute nicht; eine Vorhersage verfehlt, weil zwei
Mutanten im selben Lauf sich maskierten (ohne gesammelte Rechte ist `-A` gleichgültig) — allein
fiel der zweite wie vorhergesagt. Tests 275 → 278, Fälle 226 → 230.

**S5, Abschluss (2026-10-29).** Abgleich der Bereichszeilen 07 Top, Path, Dep, Man, V1–V7 und
02 V gegen den Code: gebaut sind Datei = Modul mit exakten Namen und Laden je Datei einmal (V1),
die drei Importformen, `pub import`, die Nichtnutzungswarnung (V3), Sichtbarkeit mit `private`
je Datei und `internal` je Paket (V2, 02 V), Modul-`let`/`var` in Abhängigkeitsreihenfolge (V5),
Namensräume mit `RES0001/0011/0012` (V6), Pakete mit Pfad und Git, Lock, MVS über Versionslinien
und `[override]` (V7, Man), Frontmatter-Abhängigkeiten (Dep), nur der Einstieg führt Anweisungen
aus und `fn main` als Einstieg (Top). Mit Uhr woanders: die Prelude-Zusätze `eprintln`,
`readLine`, `args`, `exit` (V3 I8) mit dem std-Kern (**S7**), dort auch die feste Rechtetabelle;
die Note, dass ein lokaler Name ein Modul verdeckt (V6), und `@Test`/`lyric-script test` (V4)
mit **S11**; Bereiche auf Rechten (`--allow file=./data`) und die Rechte von Host-Modulen mit
**S8** (01 S1–S2); `[lints]` mit **S11**. Das Austrittskriterium — ein Skriptprojekt aus
mehreren Dateien mit Git-Abhängigkeit, ein Einzelskript mit Frontmatter — erfüllen die
Paketfälle der Suite, die die CI auf allen vier Plattformen fährt (Git-Repositories baut der
Runner), dazu `examples/project` (Paket mit Pfad-Abhängigkeit) und `examples/scripts/square.lyrs`
(Kopf) als Schritte der CI. Gefunden über den Meilenstein: drei Schleifen über `Map.keys()`, ein
Lambda ohne Wert lief nie (S3e), `run` nahm Bytecode aus dem Cache vor den Ladefehlern (S5a), ein
Lyric-5-ICE (lyriclang/lyric#624). Je Slice Mutanten mit vorher geschriebener Vorhersage;
verfehlt: ein Reihenfolgetest mit zu wenigen Einträgen (S5a), eine `--locked`-Prüfung, die eine
andere verdeckte (S5c2), zwei sich maskierende Mutanten (S5e); jeweils geschärft oder getrennt
nachgeprüft. Neue Werkzeugfalle: Lyric 5s Map ist bis etwa acht Einträge geordnet. 278 Tests,
230 Fälle; Bytecode-Format 9.

## S6 — Slices (Plan, Entwurf 2026-10-29)

Ziel aus der Meilensteintabelle: Koroutinen und Tasks — Tasks auf VM-Frames, Scheduler je Instanz,
Generatoren, `spawn`/`await`/`TaskScope` (Top-Level), Channels, `select`, `sleep`, `Timer`,
`Semaphore`, Abbruch, `withTimeout`, I/O über Lyric-5-Tasks (07 End, Wait, N2–N9; 11 Co; Lyric 5
10 §1–§7). N1, N7, N10 entfallen (eine Instanz, ein Thread).

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S6a Tasks in der VM** | die Frames des Interpreters je Task, eine Warteschlange je Instanz; `spawn { }` → `Task<T>`, `await()`, `status()` (`Running`/`Done`/`Failed`/`Panicked`/`Cancelled`), `yieldNow()`; kooperativ (N8); der Top-Level-Code ist ein `TaskScope` (End): Kinder am Ende abgewartet, der Fehler eines Kindes bricht die Geschwister ab und endet mit Exit 1 | Konformanzfälle |
| **S6b Koroutinen** | `Coroutine<Y, R>`: `next(): ?Y`, `result()`, `isDone()`, `close()` (wirft drinnen `Cancelled`); Generator-Lambdas, `sequence { yield }`; `Coroutine :: Iterator`, `for` darüber; Warten im Generator parkt dessen Task (N3) | Konformanzfälle |
| **S6c Abbruch und Scopes** | `task.cancel()` → `Cancelled` am nächsten Wartepunkt (N9), fangbar; `TaskScope { }`, `scope.cancel()`, `spawnDetached`, `withTimeout(d) { }`; Panik im Task → `Panicked`, `await()` paniert erneut (N4); `TaskStatus<T>` mit Wert, Fehler und `PanicInfo`, `isDone()` (Lyric 5 10 §2 Regeln 10–11; aus S6a) | Konformanzfälle |
| **S6d Channels, select, Zeit** | `Channel<T>` gepuffert und ungepuffert, senden/empfangen/schließen; `select` als Builder; `sleep`, `Timer.after`; `Semaphore` (kein Mutex, N5); die Hauptschleife *standalone* wartet auf Zeitgeber; `withTimeout(d) { }` (aus S6c) | Konformanzfälle |
| **S6e I/O über Lyric-5-Tasks** | ein wartendes Native startet einen Lyric-5-Task und parkt den Skript-Task (N6, 11 Co); die ersten Natives, die das brauchen (`readLine` von stdin, `sleep` auf der Uhr); ein Callback aus einem Native darf nicht warten (Fehler) | Konformanzfälle |
| **Abschluss** | STATUS, PR, CI, Merge, Tag `s6-complete`; Bereichszeilen gegen den Code | nebenläufiges Beispiel in der CI |

Reihenfolge: a vor b vor c vor d vor e. Austrittskriterium: ein nebenläufiges Beispiel in der CI.

**S6a, Ergebnis (2026-10-29).** Der Interpreter läuft je Task: `TaskState` hält Register, Rahmen
und Stelle, `RunShared` Modul, Globale, Deskriptoren, Budget und Warteschlange; `run` ist der
Scheduler (FIFO, kooperativ: ein Task läuft, bis er endet, wartet oder weicht), `runTask` lässt
einen laufen. Neue Ops `spawn`, `await`, `yield`, `task.st`, `join` (Format 10). Ein Fehler, der
einen Kind-Task verlässt, wird mit Datensatz gehalten statt gemeldet; `await` wirft ihn erneut,
eine Panik paniert den Wartenden erneut. Sprache: `spawn { … }` → `Task<T>` (Prelude: `class
Task<T>`, `enum TaskStatus`), `await()` und `status()` als Methoden, `yieldNow()`; für die
geworfenen Mengen wirft `await` jedes `Error` (N4: `Task<T>` ohne `throws`). Das Ende des
Top-Levels — nach `fn main`, wo es Einstieg ist — ist ein `join`, nur wo das Programm `spawn`
enthält: es wartet alle Tasks ab, dann entscheidet das erste Scheitern nach End-Reihenfolge,
Fehler und Panik gleich (Exit 1 bzw. 101), auch wo es erwartet und gefangen wurde (Lyric 5 10
§4 Regel 2, §5 Regel 3; wie `TaskScope.ended` in Lyric 5s `std.task`). Eine Verklemmung paniert
den Lauf (`RT0018`, Lyric 5s Code); Lyric 5 §2 Regel 12 lässt den ältesten wartenden Task panieren — da eine
Panik nicht fangbar ist, kommt beides zum selben Ende. Vorgezogen aus S6c: `Panicked` und das
erneute Panieren in `await()`, die der Scope braucht. Mit Uhr **S6c**: das Abbrechen der
Geschwister beim ersten Scheitern, bis dahin laufen sie zu Ende; `TaskStatus<T>` mit Wert, Fehler
und `PanicInfo` (Lyric 5 §2 Regel 11 — N4 nennt nur die Zustände, eine Abweichung ist nicht
entschieden, also gilt Lyric 5) und `isDone()` (Regel 10). Gefunden: `join` nahm den ersten
*gestarteten* gescheiterten Task und ließ eine Panik immer gewinnen — gegen Lyric 5s Scope, zwei
VM-Tests rot gegen den alten Stand; `spawn(42)` lief ohne Diagnose durch; `SEM0023` stand in
keinem Katalog (der Katalog-Check fing es) → `SEM0014`, ein Block mit Parametern `SEM0001` statt
`SEM0045`, beim Lambda nicht mehr doppelt gemeldet; die Verklemmung trug einen eigenen Code
`RT0900`, obwohl Lyric 5 sie als `RT0018` kennt (Spec 16 Regel 1) — umbenannt. Spec 10 Regeln 1–3, elf Fälle; die neun
ersten rot gegen S5 geprüft, die End-Reihenfolge nageln die VM-Tests fest. Sieben Mutanten in drei
Läufen (`join` ohne Scheitern, `Failed` als `Done`, `spawn(42)` still, `await` ohne Menge; `yield`
ohne Wechsel, kein `join`; `await` ohne erneutes Werfen), alle wie vorher aufgeschrieben gefangen.
Tests 278 → 292, Fälle 230 → 241.

**S6b, Schnitt (2026-10-29).** Zwei Teile, je mit eigenem Ergebnis. **S6b1**: Koroutinen in der VM
— eigene Kontexte im ziehenden Task, Ops `co.new`, `co.next`, `yield.v`, `co.res`, `co.done`,
Format 11 — und Koroutinen-Funktionen mit `yield`, Ergebnis über `return`, `next()`, `result()`,
`isDone()` (Lyric 5 10 §1 Regeln 1–6). **S6b2**: Generator-Lambdas und `sequence { }` (Regeln
11–12), `for` über eine Koroutine. **S6b3** (nach S6b1 abgespalten, weil S6b2 sonst zu groß würde):
`close()` mit `Cancelled` am `yield`, `using let` (Regeln 9–10), ein `yield` in einer gerufenen
Funktion (Regel 13), Identität (Regel 14). `Coroutine :: Iterator`
kommt mit dem Iterator-`for` in **S7**; bis dahin kennt `for` nur Ranges und, ab S6b2, Koroutinen.

**S6b1, Ergebnis (2026-10-29).** Eine Koroutine läuft auf eigenen Registern und Rahmen im Task,
der sie zieht: der Task hält den laufenden Kontext und einen Stapel der ziehenden (`Pull`), so
dass ein Warten in der Koroutine — `yieldNow()`, `await` — den ganzen Task samt Kette parkt (N3,
Lyric 5 §2 Regel 6). Ops `co.new` (die Slots von `Y` als Immediate, die von `R` aus der
Rumpffunktion), `co.next` (Antwort in der Form von `?Y`: erst der Wert, dann das Flag — dieselbe
Belegung wie jedes Optional, so dass der Code sie unverändert übernimmt), `yield.v`, `co.res`,
`co.done`; Format 11. Ein Fehler, den der Rumpf nicht fängt, geht an den `co.next`, der ihn traf,
und wird dort erneut geworfen; eine Panik geht an den Task. Ziehen einer laufenden Koroutine und
ein `yield` ohne Koroutine paniken (`RT0014`). Im Checker: `Coroutine<Y, R>` in der Prelude,
`Coroutine<Y>` = `Coroutine<Y, void>`; eine Funktion mit diesem Ergebnis und eigenem `yield`
(außerhalb ihrer Lambdas — die AST-Läufe bekamen dafür `deep`) oder ohne Rückgabewert ist eine
Koroutinen-Funktion: ihr Rumpf wird ein parameterloses Lambda, das Parameter und Empfänger
einfängt, die Funktion gibt `co.new` davon zurück. `yield` (`SEM0038`), `return` (`SEM0039`,
`SEM0017`), `next()` als `?Y`/`bool`/`??T`, `result()` (`SEM0012` ohne `R`), `isDone()`; ein Pull
wirft für die Mengen jedes `Error` (03, wie `Task<T>`). Ein `yield` außerhalb des eigenen Rumpfs
ist bis S6b2 `NYI`. Spec 10 Regeln 4–6, 13 Fälle, alle rot gegen S6a; acht Mutanten in drei
Läufen (Flag des Yields, Referenzen am Ende, Fehler ans Ziehen, kein Ergebnis; `SEM0038`,
`SEM0039`, `deep`, kein erneutes Werfen), alle wie vorher aufgeschrieben. Der Katalog-Check fing
`RT0014` vor dem ersten Lauf. Tests 292 → 306, Fälle 241 → 254.

**S6b2, Ergebnis (2026-10-29).** Ein Lambda, dessen Block ein eigenes `yield` hat, ist ein
Generator: sein Rumpf wird zum internen Aufruf `<generator>(Block)`, den der Checker mit dem
erwarteten Typ prüft — der geschriebene Ergebnistyp oder der des Orts gibt `Y` und `R`, sonst
vereinheitlichen sich Yields und Returns zu ihnen (`unify`, `SEM0016`). Dafür ein stiller erster
Durchgang (wie bei 03 Leer: Fehler schweigen, erzeugte Funktionen werden zurückgenommen) und ein
zweiter gegen die gefundenen Typen, damit ein `yield 1` vor einem `yield 2.5` umgewandelt wird
statt als Float-Bits gelesen. `SEM0046` für einen Pfad ohne Ergebnis. `sequence { … }` erkennt der
Checker wie `spawn` und gibt den Generator des Blocks direkt (`R` = `void`). `for (x in c)` über
eine Koroutine senkt der Checker zu `while (let x = c.next())` über eine verborgene Lokale, die
die Koroutine einmal hält; `Coroutine<void>` → `SEM0007`. Gefunden: die Vorausschau auf ein Lambda
zählte nur runde Klammern, `(x: int): Pair<int, int> => x` war kein Lambda (Parser-Fehler seit S3,
jetzt `<`/`>` als Tiefe). Spec 10 Regeln 7–8, zehn Fälle, alle rot gegen S6b1; sechs Mutanten in
zwei Läufen, zwei Vorhersagen verfehlt: `>>` ohne eigene Zählung ist äquivalent (die Tiefe wird nur
zu hoch, ein Komma beendet die Vorausschau nie zu früh — der `>>`-Test ist ein Pin des Verhaltens,
kein roter Fall), und zwei Mutanten im selben Lauf (Ort ignoriert, Returns ohne Ableitung) gaben
zusammen `R` = `void` und so einen zweiten Fall rot; jeder hat seinen eigenen Fänger. Tests 306 →
312, Fälle 254 → 264.

**S6b3, Ergebnis (2026-10-29).** `close()` (Op `co.close`, der Code baut das `Cancelled`): eine nie
gezogene oder fertige Koroutine endet; eine geparkte läuft an ihrem `yield` weiter, das dort das
`Cancelled` wirft — die VM schleust es als synthetisches `throw` am Kopf der Interpreter-Schleife
ein (ein Flag, ein Register über dem Rahmen), so dass Handler und `defer` der Stelle greifen. Endet
der Rumpf mit genau diesem `Cancelled`, ist der `close` fertig; was ein `defer` dabei warf, wirft
er, das erste, der Rest hineinunterdrückt; ein anderer Fehler kommt heraus; ein `yield` danach und
ein `close` der laufenden paniken (`RT0014`). `Coroutine :: [Identity, Closeable]` in der Prelude,
`Cancelled` dazu (P17: Prelude oder `std.task`); `using let` schließt, eine fallengelassene
Koroutine warnt nicht. Ein `yield` außerhalb des eigenen Rumpfs (Regel 13) wird `yield.d` mit dem
Typschlüssel seines Werts (Debug-Text des Typs, je Programm nummeriert), `co.key` gibt der
Koroutine den ihres `Y`; jede `yield` wirft für die Mengen `Cancelled` (eine Funktion mit
geschriebenem `throws` deckt es, `SEM0034`). Format 12. Gefunden: `eq.r` verglich über `sameRef`,
das nur `ScriptObject`, `ScriptString` und `Nil` kennt — zwei Verweise auf eine Koroutine (und
einen Task) waren nie gleich (Probe vorher `false`); und ein Task war seit S6a in `Any`
umwandelbar, obwohl die VM ihn ohne Deskriptor hält — Tasks und Koroutinen sind bis S7 keine
Interfacewerte (Abweichung in Spec 10). Spec 10 Regeln 9–10, 13 Fälle, zwölf rot gegen S6b2 (der
dreizehnte, kein Interfacewert, ist ein Pin: unter S6b2 war die Koroutine gar nicht `Closeable`).
Sechs Mutanten in zwei Läufen, alle gefangen; eine Vorhersage vor dem Lauf korrigiert (ohne
Einschleusen läuft das `yield` erneut und paniert sofort), und `a_yield_after_the_close_panics`
bleibt unter diesem Mutanten aus dem falschen Grund grün — ein Panikfall vergleicht nur den Code;
die Unit-Tests fangen ihn. Tests 312 → 319, Fälle 264 → 277.

**S6c, Schnitt (2026-10-29).** Drei Teile. **S6c1** Abbruch: `task.cancel()` markiert, jedes
Warten im Task (`await`, `yieldNow`, das Ende des Top-Levels) wirft `Cancelled` — das, in dem er
steht, sofort, jedes spätere vor dem Warten (Lyric 5 10 §3 Regeln 1–3); ein Task, der mit
`Cancelled` endet, ist `Cancelled` und kein Scheitern; das erste Scheitern im Top-Level bricht die
Geschwister ab (07 End, §4 Regel 2); `spawnDetached { }`, auf den niemand wartet und der nur
`Cancelled` werfen darf (§2 Regel 3). **S6c2** `TaskScope`: `TaskScope.new()`, `scope.spawn`,
`close()` wartet, erstes Scheitern bricht ab, `scope.cancel()`, ein geschlossener Scope nimmt keinen
Task (§4). **S6c3** `TaskStatus<T>` mit Wert, Fehler und `PanicInfo`, `isDone()` (§2 Regeln 10–11,
§5). `withTimeout(d) { }` braucht die Uhr und wandert zu **S6d** (Zeit).

**S6c1, Ergebnis (2026-10-29).** `t.cancel()` (Op `task.cancel`) markiert den Task und nimmt ihn aus
dem Warten, in dem er steht (`waitingOn`: aus der Warteliste des anderen Tasks, zurück in die
Schlange). `await`, `yieldNow` und `join` prüfen am Anfang, ob ihr Task abgebrochen ist, und werfen
dann ein `Cancelled`, das die VM baut — das Modul nennt den Prelude-Typ (Format 13) —, über das
synthetische `throw` aus S6b3 an der Stelle des Wartens; ein `yield` kehrt dafür zum `yield` selbst
zurück (`yielded`). Ein Task, der mit `Cancelled` endet, ist `Cancelled` und kein Scheitern; das
erste Scheitern, Fehler oder Panik, bricht die übrigen Tasks des Top-Levels ab (07 End, endlich
gebaut). `spawnDetached { }` (Op `spawn.d`): nicht im `join`, sein Block bekommt die Klausel
`throws Cancelled` (`SEM0034` über den vorhandenen Abgleich), seine Panik beendet den Lauf. Für die
Mengen wirft `yieldNow()` `Cancelled`. Gefunden: der Konformanz-Runner kannte kein Zeitlimit — ein
Abbruch, der nie wirkt, hätte die Suite angehalten statt rot gemacht (die Gegenprobe gegen S6b3
hätte gehangen); jetzt 60 s je Aufruf, und ein Fall endet dann rot. Mutanten, die den Abbruch
ganz abschalten, würden aus demselben Grund hängen und blieben aus; sechs endliche in zwei Läufen,
alle wie vorher aufgeschrieben. Ein S6a-Test nahm ausgerechnet `cancel()` als Methode, die ein Task
nicht hat — Vorhersage verfehlt, Test auf `stop()`. Spec 10 Regeln 11–12, neun Fälle, alle rot gegen
S6b3. Tests 319 → 324, Fälle 277 → 286.

**S6c2, Ergebnis (2026-10-29).** `TaskScope.new()` (Op `scope.new`; der Checker fängt den statischen
Aufruf ab), `scope.spawn { }` (`spawn.s`, der Task gehört dem Scope statt dem Top-Level), `close()`
(`scope.close`: wartet wie `join` über die Tasks des Scopes, dann wirft er das erste Scheitern oder
paniert erneut; ein abgebrochener Task, der hier wartet, bricht die Tasks des Scopes ab und wartet
weiter, Regel 4), `scope.cancel()`; ein geschlossener Scope nimmt keinen Task (`RT0008`, Lyric 5s
Code der Panik). Das erste Scheitern eines Scope-Tasks bricht dessen Geschwister ab, nicht die des
Top-Levels. `TaskScope :: Closeable` in der Prelude, `using let` schließt ihn; kein Interfacewert
(wie Task und Koroutine). Format 14. Spec 10 Regel 13, acht Fälle, alle rot gegen S6c1; sechs
Mutanten in drei Läufen, alle wie vorher aufgeschrieben — drei davon (kein Abbruch der Geschwister,
keiner beim Warten in `close`, `scope.cancel` ohne Wirkung) hängen einen Fall auf und fallen über das
Zeitlimit des Runners, das S6c1 brachte. Tests 324 → 328, Fälle 286 → 294.

**S6c3, Ergebnis (2026-10-29).** `t.status()` ist `TaskStatus<T>` wie in Lyric 5 — `Running`,
`Done(value)`, `Failed(error)`, `Cancelled`, `Panicked(info)` mit `PanicInfo { code, message,
trace }` —, `t.isDone()` dazu. Der Checker baut den Wert aus der Zustandsnummer der VM als Kette
von `MakeVariant` über drei neue Ops, die einen beendeten Task ohne Warten und ohne
Abbruchprüfung lesen (`task.val`, `task.err`, `task.pinfo`); Format 15. `TaskStatus<T>` ist kein
`Equatable` (Lyric 5s auch nicht): die S6a/S6c1-Fälle und -Tests, die einen Status mit `==`
verglichen, matchen ihn jetzt. Spec 10 Regel 1 neu, vier Fälle dazu, zwei umgeschrieben; fünf
rot gegen S6c2, der sechste (`match` auf `.Cancelled`) ein Pin. Vier Mutanten in zwei Läufen; einer
blieb zweimal grün — erst lag der Wert noch vom `await` im Register, dann stand dort die Konstante
1, mit der die Kette `Done` erkennt, und der Task gab ebenfalls 1 —, der Fall nimmt jetzt 7. Eine
Probe-Vorhersage verfehlt: `TaskStatus.Running == …` meldet zuerst `SEM0060` (die generische
Variante braucht den Typ vom Ort), der Fall vergleicht zwei Status. Tests 328 → 330, Fälle 294 →
298.

**S6d, Schnitt (2026-10-29).** Drei Teile. **S6d1** `Channel<T>` und `Semaphore` in der VM.
**S6d2** `select`: `Select`/`Selection` als Prelude-Quelltext in Script (wie Lyric 5s `std.task`
sie in Lyric schreibt; source-first), über drei VM-Intrinsics — ein Kanal ist bereit, ein Task
beobachtet einen Kanal, ein Task parkt bis zur Regung eines beobachteten. **S6d3** Zeit:
`Duration`, `sleep`, `Timer.after`, `.timeout(d)` im Select, `withTimeout` (Prelude-Quelltext mit
eigenem `TaskScope`, damit ein scheiternder Arbeits-Task nicht den Lauf scheitern lässt) und der
Scheduler, der auf den frühesten Zeitgeber wartet.

**S6d1, Ergebnis (2026-10-29).** `Channel<T>.new(capacity)` (ungepuffert bei 0), `send`, `recv(): ?T`,
`close()`, `ChannelClosed` in der Prelude; `Semaphore.new(n)` mit `acquire`, `tryAcquire`,
`release`, `available`. Ein Kanal hält Puffer, wartende Empfänger und wartende Sender samt Wert;
`recv` antwortet in der Form von `?T` wie ein Pull. Ein schon übergebener Wert oder eine übergebene
Erlaubnis gehört dem Task, auch wenn ihn danach ein Abbruch weckt — der wirkt am nächsten Warten
(sonst ginge der Wert verloren). Ein Abbruch nimmt den Task auch aus den Wartelisten von Kanal und
Semaphor. Dazu ein statischer Aufruf auf einer Typinstanz, `Channel<int>.new(1)`, den es bisher
nicht gab. Format 16. Spec 10 Regeln 14–15, zehn Fälle, alle rot gegen S6c3; sechs Mutanten in zwei
Läufen, alle wie vorher aufgeschrieben (ohne Hänger: jede Verklemmung paniert mit `RT0018`). Ein
Fall kam beim Entwerfen der Mutanten hinzu: die Regel, dass der Wert eines wartenden Senders auf den
frei gewordenen Pufferplatz rückt, hatte keine Probe. Tests 330 → 336, Fälle 298 → 308.

**S6d2, Ergebnis (2026-10-29).** `Select.on(c) { v => … }.on(…) { … }.run()` ist Prelude-Quelltext in
Script: eine Kette von Fällen hinter dem Interface `SelectCase` (`ChannelCase<T>`: bereit?, beobachten,
feuern = `body(channel.recv())`), `Selection.on<T>` als generische Methode, `run()` feuert den ersten
bereiten Fall, sonst beobachtet es alle Kanäle und parkt. Die VM gibt dafür drei Intrinsics, die nur
Quelltext der Prelude rufen kann (`__chanReady`, `__chanWatch`, `__parkWatched`; Benutzercode sieht
die Namen nicht, `SEM0002`): `chan.ready`, `chan.watch`, `park.w`. Ein gepufferter Wert, ein Sender,
der zu warten beginnt, und ein `close` wecken die Beobachter eines Kanals; ein Abbruch nimmt den Task
von allen Beobachtungen. Format 17. Spec 10 Regel 16, sieben Fälle (einer kam beim Entwerfen der
Mutanten hinzu: ein Kanal, der schließt, während der Select wartet), alle rot gegen S6d1; fünf
Mutanten in zwei Läufen, alle wie vorher aufgeschrieben; „das Weck-Flag wird übergangen“ blieb als
äquivalent aus (nach dem Wecken ist die Beobachtungsliste leer, `park.w` läuft ohnehin weiter).
Tests 336 → 340, Fälle 308 → 315.

**S6d3, Ergebnis (2026-10-29).** Der Lauf hält seine Zeitgeber auf einer eigenen monotonen Uhr
(Lyric 5s `Monotonic`): vor jedem Schritt wecken die fälligen ihre Schläfer hinter den bereiten Tasks
— in der Reihenfolge ihrer Fristen — oder schließen den Kanal ihres `Timer`; ist kein Task bereit,
schläft der Lauf (Lyric-5-`sleep`) bis zum frühesten, erst ohne Zeitgeber ist es eine Verklemmung.
Ops `sleep`, `timer.after`; Format 18. `Duration` (privates Feld, `of…`-Funktionen), `sleep`,
`Timer.after`, `TimedOut`, `.timeout(d)` im Select und `withTimeout` sind Prelude-Quelltext;
`withTimeout` startet seinen Block in einem eigenen Scope, damit dessen Scheitern nur aus
`withTimeout` kommt und nicht den Lauf scheitern lässt (Script-Besonderheit: das Top-Level ist ein
Scope). Gefunden: `execute` fragte den VM-Task mit `yieldNow()` ab und hätte geschlafen; nach einem
erfolglosen Nachgeben schläft es jetzt eine Millisekunde. Und das Flag „das Programm startet Tasks“
setzte jedes `scope.spawn`, über die Prelude also jedes Programm — es endete mit einem `join`; das
fing der S6a-Test „nur ein Programm, das Tasks startet, endet mit `join`“, das Flag gehört jetzt
dem einfachen `spawn` allein (der erste Fix griff nicht: der Wächter des Patch-Skripts übersprang eine
Löschung, deren neuer Text im alten steckte). Spec 10 Regel 17, elf Fälle, alle rot gegen S6d2;
drei Mutanten in zwei Läufen, alle wie vorher aufgeschrieben; drei naheliegende blieben aus (bei
einem fälligen Zeitgeber ist die Reihenfolge gleich, ein Lauf ohne Schlafen kreist nur, ein beim
Abbruch stehengebliebener Zeitgeber ließe einen beendeten Task wieder anlaufen). Tests 340 → 343,
Fälle 315 → 326.

**S6e, Ergebnis (2026-10-29).** Ein wartendes Native startet einen abgekoppelten Lyric-5-Task und
parkt den Skript-Task (Op `read.line`, Format 19); der Lyric-5-Task legt ihn zurück in die Schlange
und meldet sich über einen Lyric-5-Kanal, auf den der Lauf wartet, wenn nichts bereit ist — mit dem
frühesten Zeitgeber als Timeout. Solange ein Native aussteht, gibt der Lauf bei jedem Schritt an
Lyric 5 ab, sonst verhungerte der Leser hinter einem Task, der nur `yieldNow()` ruft. Der erste
Nutzer ist `readLine()` der Prelude (07 V3 I8; aus der S7-Liste vorgezogen, wie die S6e-Zeile ihn
nennt): die nächste Zeile ohne Zeilenende, `null` am Ende; ein Lesefehler beendet die Eingabe bis
`std.io` `IoError` bringt (**S7**). Ein Abbruch beendet das Warten, eine danach gelesene Zeile fällt
weg. `sleep` „auf der Uhr“ kam anders als die Zeile sagt schon mit S6d3 (Zeitgeber-Schlange, im
Leerlauf Lyric-5-`sleep`); „ein Callback aus einem Native darf nicht warten“ setzt Callbacks voraus,
die erst die Host-API bringt (**S8**). Der Konformanz-Runner kann `stdin:`. Spec 10 Regel 18, fünf
Fälle, alle rot gegen S6d3; zwei Mutanten in zwei Läufen, beide gefangen — kein Abgeben an Lyric 5
über das Zeitlimit; ein Leser, der den Task nicht zurücklegt, dreimal über die Verklemmungspanik
(er senkt den Zähler offener Natives, der Lauf sieht also zu Recht eine Verklemmung) und nur einmal
über das Zeitlimit, anders als vorher aufgeschrieben; den Abbruch eines *wartenden* Lesens prüft
kein Fall — bei leerer Eingabe kommt das Dateiende zuvor, der Fall prüft den Abbruch vor dem Warten.
Tests 343 → 344, Fälle 326 → 331.

**S6, Abschluss (2026-10-29).** Abgleich der Bereichszeilen 07 End, Wait, N2–N9 und 11 Co gegen den
Code: gebaut sind N2 (Koroutinen, `next`/`result`/`isDone`/`close`, Generator-Lambdas, `sequence`),
N3 (Warten parkt den Task, auch im Generator), N4 (`spawn`, `Task<T>`, `await`, `status` mit Werten,
`Panicked`, `TaskScope`, `spawnDetached`), N5 (`Channel`, `select`, `sleep`, `Timer.after`,
`Semaphore`), N6 (ein Scheduler je Instanz; *standalone* pumpt die Laufzeit und wartet auf Zeitgeber
und Natives), N8 (kooperativ, `yieldNow`), N9 (`cancel`, `scope.cancel`, `withTimeout`, `Cancelled`
fangbar), End (Top-Level als Scope, das erste Scheitern bricht ab, `spawnDetached` nicht abgewartet)
und 11 Co (VM-Rahmen je Task, Natives über Lyric-5-Tasks). Mit Uhr woanders: `Coroutine :: Iterator`
und `for` über jedes Iterable, `os.signals` als Kanal mit dem Recht `os` (N5, Lyric 5 §12), `IoError`
für `readLine` und Tasks/Koroutinen/Kanäle als Interfacewerte (mit Deskriptoren) in **S7**; Wait
(eingebettet `call`/`start`/`step`), das Anhalten der Instanz samt Tasks über das Budget (N8, 01 S5b)
und Callbacks aus Natives in **S8**; P17 (Ort der Prelude-Namen) beim Maintainer. Entfallen wie
entschieden: N1, N7, N10, mit ihnen Lyric 5 §8 (Atomics), §9 (Threads), §10 `Mutex`/`RwLock`/`Once`
und §11 (Pools) — `Semaphore` schützt Abschnitte über Wartepunkte (02 W). Das Austrittskriterium,
ein nebenläufiges Beispiel, erfüllt `examples/concurrent/pipeline.lyrs` (Generator, Kanäle, drei
Arbeiter, Semaphor, `select` mit Timeout) als Schritt der CI auf allen vier Plattformen. Gefunden über
den Meilenstein: `join` nahm den ersten *gestarteten* scheiternden Task; `spawn(42)` ohne Diagnose;
zwei Codes außerhalb des Katalogs bzw. gegen Lyric 5s Nummer; `eq.r` hielt zwei Verweise auf eine
Koroutine nie für gleich; ein Task war in `Any` umwandelbar; die Lambda-Vorausschau kannte `<…>`
nicht (seit S3); der Runner hatte kein Zeitlimit; `execute` hätte im Leerlauf gekreist; jedes
`scope.spawn` markierte das Programm als Task-startend. Lehren: Wächter in Patch-Skripten (Löschung
gegen Einfügung), Testwerte, die keine Konstante der Nachbarschaft sind, Mutanten vor der Vorhersage
auf Beobachtbarkeit prüfen. 344 Tests, 331 Fälle; Bytecode-Format 19.

## S7 — Slices (Plan, Entwurf 2026-10-29)

Ziel aus der Meilensteintabelle: der std-Kern — die nativen Kerntypen und die Module, die die
Zielprogramme „Terminal-Werkzeug“ und „Automatisierung“ (02) brauchen, die feste Rechtetabelle,
die Kostenregeln der schweren Natives (01 S5c), dazu der Slice „Aufrufpfad der VM“ aus dem
Ergebnis von Messpunkt 1 und **Messpunkt 3**. Quellen: 12 Um, Src und die Einzelheiten; 03 S,
Str, Eq, Leer, Lit, Index; 05 Iteratoren und E7; 07 V3 I8; 01 S5c, S8; 11 V3, Gen, std. Die API
folgt Lyric 5s `std` (Namensgesetz N1–N13), angepasst an Script-Typen; was Lyric 5 nicht hat
(`BigInt`, `cli`, `csv`, `log`, `fs.glob`), entscheidet der Slice, der es bringt, nach 12. Mit
Uhr aus früheren Meilensteinen hierher: Array-Muster und `Hashable` (S3), `typeOf([1, 2])`
(S3i), Display mit den Prelude-Interfaces (S3), `e.suppressed()` (S4b), die Prelude-Zusätze
`eprintln`, `args`, `exit` und die feste Rechtetabelle (S5), `Coroutine :: Iterator`, `for` über
jedes Iterable, Tasks/Koroutinen/Kanäle als Interfacewerte, `IoError` für `readLine` und
`os.signals` (S6).

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S7a std als Script-Module** | `import std.<m>` löst auf Quelltexte im Binary auf (`std/*.lyrs`, eingebettet mit Lyric 5s `comptime embed`): Logik in Script (12 Src), übersetzt wie ein Paket und mit dem Programm im Bytecode-Cache; *vorkompiliert* ins Binary (11 std) kommt mit `pack` (S13), das dieselbe Mechanik braucht — bis dahin übersetzt der erste Lauf nach einem Update die importierten std-Module mit. Natives der std als `__name(…)`-Intrinsics, nur in std-Dateien erkannt (wie die der Prelude seit S6), mit Signaturen aus einer Tabelle, die Checker und VM teilen. Die Rechtetabelle je Modul fest (12 Rechte) statt der vorläufigen aus S5e; die Testtabelle `LYRIC_SCRIPT_RIGHTS` retiriert mit ihr, ihre Fälle importieren echte Module | ein std-Modul importiert und gerufen; Rechte-Fälle gegen echte Importe |
| **S7b Listen** | `T[]` nativ in der VM (`ScriptArray`, getrennt für Skalare und Referenzen — `List<int>` ungeboxt, 11 Gen), `List<T>` als Alias; Literale, `[]` mit Leer-Inferenz (03 Leer), `FromArrayLiteral` (03 Lit); `xs[i]`, `xs[^n]`, `xs[i] = v` mit Bereichsprüfung, `xs[a..b]` kopiert (03 S); die Methoden von Lyric 5s `List` ohne die Sichten (`length()`, `push`, `pop`, `insert`, `remove…`, `contains` …), `+` und `xs * n` (12 Container), `in`/`!in`, `==` über `Equatable`-Elemente; `Index<K>`/`IndexSet<K>` für eigene Typen (03 Index); Array-Muster; `typeOf([1, 2])` sagt `int[]`; `e.suppressed()`; der Text einer Liste in der Debug-Form | Konformanzfälle; Kostenregeln für `+` und `xs * n` |
| **S7c Iteratoren** | generische Interfaces (`interface I<T>`, Lyric 5 §5 — seit S3 ohne Uhr, gefunden in S7b2b); `FromArrayLiteral<T>`; eine Liste als Interfacewert mit Deskriptor (`typeOf([1, 2])`); `Iterator { type Item; fn next(): ?Item }` ohne Fehlertyp (05), `Iterable`, `FromIterator`; `for` über jedes Iterable, auch eigene Typen, und `for` schließt `Closeable`-Iteratoren (05 E7); `Coroutine :: Iterator`; Tasks, Koroutinen und Kanäle als Interfacewerte mit Deskriptoren; `std.iter` in Script mit den Adaptern von Lyric 5s `iter` und den Listen-Methoden darüber (`map`, `filter`, `sortedBy`, `retain` …); `sort` nativ | Konformanzfälle; Kostenregel für `sort` |
| **S7d Map und Set** | `Map<K, V>` und `Set<T>` nativ, eine eigene Hash-Tabelle in Einfügereihenfolge (12 Src; 01 S8: keine Adress-Hashes), `string`-Schlüssel ohne Hülle (11 Gen); **Synthese** von `Equatable` und `Hashable` für Structs, Enums und Tupel, deren Felder es sind (03 Eq; `float` nicht `Hashable`), Klassen über `Identity` mit einer Objektnummer statt der Adresse; Map-Literal, `[:]` (`FromMapLiteral`), `m[k]` → `?V`, `m[k] = v`, `in`, die Methoden von Lyric 5s `Map`/`Set`; `Deque` und `Heap` in Script (12 Container) | Konformanzfälle; Reihenfolge mit mehr als einem Dutzend Einträgen |
| **S7e Strings und Formate** | die String-Methoden von Lyric 5s `core`/`string` an `string` (03 Str: `length()` in Bytes, `s[i]` das Zeichen ab Byte `i`, `s[a..b]` neu, `chars()`, `lines()`, `split`, `trim…`, `lower`/`upper`, `replace`, `repeat`, `Pattern` …), Zahlen aus Text; `Display` und `Debug` als Prelude-Interfaces, jeder Wert druckbar — `{x}` fällt auf `Debug` zurück (03 Eq); `std.fmt` mit Formatangaben in f-Strings (`{n:>6}`, `{x:.2}`, `{x:?}`); `print`/`println` für jeden Wert | Konformanzfälle; Kostenregeln für `repeat`, `replace`, `split` |
| **S7f Zahlen, `BigInt`, `Bytes`** | Konversion über `From`/`Into` (05 D6, P19) mit 05 §13 Regel 9; die Zahl-Interfaces `Num`, `Signed`, `Integer`, `Float` von Lyric 5 (12 §Numbers, ohne Uhr — P25), `sum`/`product` von `std.iter` darauf; Typkonstanten am Typ (`int.max`, `float.epsilon`), `std.math` (Weltkonstanten, die Funktionen von Lyric 5s `math`), `checked*`/`saturating*`/`wrapping*` und `+% -% *%` (03 Überlauf); `BigInt` nativ (Lyric 5 hat keins: eine eigene Implementierung in der VM, 02 T1) mit Literalen über `FromIntLiteral`; `Bytes` mit `b"…"`, Index, kopierenden Slices, UTF-8 hin und zurück; `std.random` — geseedet ohne Recht, ungeseedet mit `os` (01 S8) | Konformanzfälle; Kostenregeln für `BigInt`-Multiplikation, -Division und -Text |
| **S7g I/O und Dateien** | `std.io`: `Reader`/`Writer` über `Bytes` (Go-Form), `IoError { kind }`, stdin/stdout/stderr, die `print`-Familie, `readLine()` wirft `IoError`; `eprintln` in der Prelude (07 V3 I8); `std.fs` als Adapter über Lyric 5s `fs` (wartende Natives über Lyric-5-Tasks wie seit S6e), `fs.glob` und `std.path` in Script | Konformanzfälle mit Dateien im Fallordner |
| **S7h Prozesse, Umgebung, Zeit** | `std.process` (`Command`-Struct, Lauf mit Ausgabe und Exit-Code), `std.os` (Umgebung; `signals` als Kanal mit dem Recht `os`), `args` und `exit` in der Prelude; `std.time` als Adapter über Lyric 5s `time` | Konformanzfälle |
| **S7i Batterien** | in Script, je eine API (12 Um): `std.test` (`assert…` nach Lyric 5s `test`; `@Test`, Subtests, `@Bench` und `lyric-script test` mit S11), `std.cli` (Argumente, Flags, Optionen, `--help`), `std.log`, `std.csv` (RFC 4180) | Konformanzfälle |
| **S7j Aufrufpfad der VM** | aus Messpunkt 1: Frames ohne `List`, aufgelöste Funktionstabelle, eine Wachstumsprüfung je Aufruf, Fuel an Rücksprüngen statt je Aufruf | Bench von S1 vorher/nachher, Erwartung vorab |
| **S7k Messpunkt 3** | Bench-Suite: die Programme von Messpunkt 1 als Script-Quelltext, dazu Programme über die Kerntypen (Wörter zählen, Sortieren, Map-Last, Strings bauen), je auch als 4.x-Programm; dieselbe Maschine; Ratchet ≥ 5× | Bericht `bench/README.md` mit Erwartung vorab und Kontrolle |
| **Abschluss** | die Zielprogramme Terminal-Werkzeug und Automatisierung (02) in der Form der entschiedenen API als Beispiele in der CI; STATUS, PR, CI, Merge, Tag `s7-complete`; Bereichszeilen gegen den Code | Zielprogramme in der CI auf allen Tier-1-Zielen |

Reihenfolge: a bis i in dieser Folge — Listen vor Iteratoren (Adapter liefern Listen), beide vor
Map und Set (`keys()`, `entries()`), Listen vor Strings (`split`), `Bytes` vor I/O; j unabhängig,
aber vor k; k zuletzt, wenn alle Kerntypen stehen. Ein Slice, der zu groß wird, wird wie in S5
und S6 geteilt, bevor er gebaut wird. **Kostenregeln**: jedes schwere Native rechnet proportional
ab (`budget.charge(n)`, 01 S5c) und bekommt seinen Test im Slice, der es bringt; das Prüfen der
Deadline in langen Schleifen kommt mit dem Budget (S8). **Spec**: Kapitel 12 wächst je Slice um
Regeln und Fälle; die Sprachteile (Literale, Index, `for`, Synthese) gehen in 03, 07, 08 und 09.
Austrittskriterium: die Zielprogramme laufen in der CI; Messpunkt 3 ≥ 5×.

**S7a, Ergebnis (2026-10-29).** Die Script-Quellen der std liegen in `std/` neben `src/` und kommen
über Lyric 5s `comptime embed` ins Binary (`src/stdsrc.lyr`: Modulliste, Quelltext je Name, die
Prelude); auch die Prelude ist jetzt eine Datei statt eines Strings im Checker. `import std.<m>`
nimmt nie eine Datei des Programms oder ein Paket — ein Pfad mit `std` vorn geht in die Tabelle,
ein fehlendes Modul ist `RES0003`; die Module bilden ein eigenes Paket (`internal` bleibt ihres)
und werden mit dem Programm übersetzt, ihr Text geht also in den Cache-Schlüssel. Natives der
std: `__os_env(name)` im Rumpf einer std-Funktion ruft `os.env` der VM-Tabelle, der Typ ist die
Signatur der Funktion; der Codegenerator vergleicht die Slots mit der Tabelle. Erste Module:
`std.os` (`env`) und `std.fs` (`exists`), Format 20. Die Rechtetabelle ist fest (Spec 17 Regel 1):
`std.fs` → `file`, `std.net`/`std.http` → `net`, `std.process` → `process`, `std.os`, `std.time`
und `std.random` → `os` — `std.random` nur bis S7f, das den geseedeten Generator vom System
trennt —, jedes andere Modul nichts; `LYRIC_SCRIPT_RIGHTS` retiriert, die Rechte-Fälle
importieren echte Module. Gefunden: der Runner ignorierte `stderr-has:` in einem abgelehnten
Fall still (ein neuer Fall war darum gegen S6 grün) — er liest jetzt die Diagnosen. Spec 12
Regel 2, vier Fälle neu, drei Rechte-Fälle umgeschrieben und einer dazu; sieben rot gegen S6, der
achte (nur die std erreicht die Natives) hütet den Zugang. Mutanten in drei Läufen: alle
gefangen, einer zusätzlich von einem S6d2-Test, den die Vorhersage vergessen hatte; das Entfernen
der Slot-Prüfung ist heute unbeobachtbar (kein Native weicht ab). Tests 344 → 348, Fälle 331 → 336.

**S7b, geteilt (2026-10-29).** Zu groß für einen Slice; drei Teile. **S7b1** das Listen-Objekt der
VM, Literale mit dem Typ des Orts, Index lesen und schreiben, `length`/`push`/`pop`, `for` über
eine Liste, die Debug-Form. **S7b2** die übrigen Methoden von Lyric 5s `List` ohne Sichten, `^n`,
kopierende Slices, `+`, `xs * n` (Kostenregeln), `in`/`!in`, `==`, das leere Literal mit der
ersten Verwendung (03 Leer), `FromArrayLiteral`, eine Liste als Interfacewert mit Deskriptor,
`typeOf([1, 2])`, `e.suppressed()`. **S7b3** `Index<K>`/`IndexSet<K>` für eigene Typen und die
Array-Muster.

**S7b1, Ergebnis (2026-10-29).** `ScriptArray` hält die Skalar- und die Referenz-Slots seiner
Elemente getrennt, `ns` und `nr` je Element (`List<int>` ungeboxt, ein Tupel als seine Slots);
zehn Ops (`list.new`, `list.push`, `list.get.s/.r/.n`, `list.set.s/.r/.n`, `list.len`,
`list.pop`), die Ein-Slot-Formen am Ort, die mehrteiligen über Index und Liste an den Basen;
Format 21. Im Compiler ein `TExpr.ListOp` für alle Operationen und ein `Place.Item` für
`xs[i] = v` und `xs[i] op= v` (Liste und Index einmal ausgewertet). Ein Literal hat den Typ des
Orts, sonst den seiner Elemente — ein `int` unter `float`s wird `float` (03 Mix) —; `[]` braucht
den Ort bis S7b2. `for (x in xs)` ist eine Indexschleife über die einmal gehaltene Liste, die
Länge vor jedem Schritt gelesen, die Bindung je Element frisch. Die Debug-Form ist eine
Funktion je Listentyp; über einem Typparameter erst mit S7c. Ein Index außerhalb ist
`LYS-RT0003` (Lyric 5s Nummer). Was bis S7b2 fehlt — `==`, eine Liste als Interfacewert —, sagt
jetzt `NYI0001` statt eines Fehlers, der wie eine Regel klang; ein Pin auf „Listenliteral noch
nicht“ retirierte mit seiner Regel. Spec 03 Regeln 16–17, 07 Regel 6, 08 Regel 3, acht Fälle,
alle rot gegen S7a; drei VM-Tests in Assembler halten die Konvention der Basen fest. Vier
Mutanten in einem Lauf, alle wie vorhergesagt gefangen; ein fünfter (`pop` ohne die Kennung der
schlichten Referenz) ist äquivalent. Tests 348 → 351, Fälle 336 → 344.

**S7b2, geteilt (2026-10-29).** **S7b2a** `extend<T> T[]` (eine Sprachlücke: der Block meldete
`SEM0124`, obwohl 03 ihn entschieden hat), die Methoden in Script, Operatoren, Slices; **S7b2b**
`^n` und offene Bereiche, das leere Literal mit der ersten Verwendung (03 Leer),
`FromArrayLiteral`, eine Liste als Interfacewert mit Deskriptor, `typeOf([1, 2])`,
`e.suppressed()`.

**S7b2a, Ergebnis (2026-10-29).** Ein eingebauter Typeintrag `List` mit einem Typparameter trägt
die Methoden aller Listen; `extend<T> T[] { … }` (auch `List<T>`) fügt hinzu, `this` ist die
Liste, der Empfänger bindet das Element, und die Kopien bekommen ihre Deskriptoren als versteckte
Parameter, weil eine Liste keinen hält. Die Methoden, die nicht vergleichen, stehen in Script in
der Prelude (`isEmpty`, `get`, `first`, `last`, `pushAll`, `insert`, `removeAt`, `removeWhere`,
`clear`, `truncate`, `swap`, `reverse`, `reversed`, `fill`), ebenso die Helfer von `+`, `*` und
Slices; drei Intrinsics dazu (`__listTruncate`, `__listChanges`, `__listCheck`) und
`__boundsPanic` für `RT0003` aus Script. `__`-Namen nennt nur die Bibliothek. **Abweichung vom
Plan:** `Equatable` gibt es in Script noch nicht als Interface (S3h synthetisiert Gleichheit je
Typ), also schreibt der Checker `contains`, `indexOf`, `remove`, `dedup`, `==` und `in` je
konkretem Elementtyp; über einem Typparameter erst mit S7d. Kostenregeln für `+` und `xs * n`
entfallen: sie sind Bytecode, den das Fuel zählt, kein Native. **Korrektur an S7b1:** dessen `for`
besuchte nachgeschobene Elemente — eine Erfindung; Lyric 5s `List`-Iterator paniert nach einer
Längenänderung (`RT0016`), also zählt die Liste jetzt ihre Änderungen (`list.changes`,
`list.check`, Format 22) und jeder Schritt prüft. Typnamen klammern `(?int)[]` und
`(fn() -> int)[]`. Spec 03 Regel 16, 05 Regel 12, 07 Regel 6, 08 Regel 3; elf Fälle neu, einer
umgeschrieben; alle rot gegen S7b1 außer dem umgeschriebenen `for` (dessen andere Hälfte). Vier
Mutanten: einer überlebte wie vorhergesagt (Element an Index 0), einer gegen die Vorhersage (der
Deskriptor-Fall brauchte den Deskriptor gar nicht — der Text eines `T` geht über die Tabelle des
Werts); beide Fälle geschärft, beide Mutanten danach gefangen; ein Unit-Test fing einen dritten
mit, den die Vorhersage nur dem Fall zugeschrieben hatte. Tests 351 → 353, Fälle 344 → 355.

**S7b2b, Ergebnis (2026-10-29).** In den Klammern einer Liste zählt `^n` vom Ende — Lesen,
Schreiben, Bereichsenden; die Liste wird dafür einmal gehalten —, und ein Bereich darf seine
Enden auslassen (`xs[a..]` ist `xs[a..^0]`, `xs[..b]`, `xs[..]`); der Parser kennt `^` nur dort
(`Expr.FromEnd`). `var xs = []` und `let xs = []` nehmen den Typ der ersten festlegenden
Verwendung (03 Leer) über den zweiten Durchlauf, den `var x = null` schon hat: ein `push`, eine
Zuweisung, die Bindung an einer Stelle, die eine Liste nimmt; sonst `SEM0010` mit dem zu
schreibenden Typ. `e.suppressed()` an der Bindung einer Klausel ist ein `Error[]` (Op
`list.supp`, Format 23). **Gefunden:** der erste Durchlauf verwirft die Funktionen, die er
schreibt, aber die Caches synthetisierter Funktionen behielten deren Indizes — neben `var x =
null` auf oberster Ebene druckte `println(P { a = 1 })` eine leere Zeile (seit S3b/S3h);
`dropFunctionsFrom` räumt jetzt jeden Cache. **Lücke ohne Uhr gefunden:** generische Interfaces
(`interface I<T>`, Lyric 5 §5; 03 übernimmt Lyric 5s Generics) lehnt der Parser ab, und kein Plan
nennt sie — Uhr jetzt **S7c**, wo `FromIterator<T>` sie braucht; mit ihnen gehen
`FromArrayLiteral<T>` (Mitglied `fromArrayLiteral` nach der Namensregel von Spec 03 Regel 14)
und die Liste als Interfacewert mit Deskriptor samt `typeOf`-Prüfstein dorthin, die dieselbe
Tabellenmechanik brauchen (P18). Spec 03 Regel 8, 06 Regel 10, 08 Regel 3; sieben Fälle, alle rot
gegen S7b2a. Vier Mutanten in einem Lauf, alle wie vorhergesagt. Fälle 355 → 362.

**S7b3, Ergebnis (2026-10-30).** `Index<K>`/`IndexSet<K>` sind in Lyric 5 generische Interfaces
und gehen mit P18 nach S7c; S7b3 sind die Listenmuster (Lyric 5 §9s Array-Muster): `[p, q]`,
`[first, ..rest]`, `[a, .., z]`, ein `..` höchstens (`LYS-PAR0033`, gemeldet ohne Abbruch wie in
Lyric 5), vor dem `..` von vorn, danach vom Ende gezählt, `..name` eine Kopie (09 Y6), die Länge
vor jedem Element geprüft, durch ein Optional hindurch, in `match`, `let … else`, `if let`. Die
Abdeckung zählt Längen wie Rust: jede Länge bis zur ersten, die kein Muster ohne `..` erreicht
und jedes mit `..` deckt, diese für alle längeren (`Space.Seq`); der Zeuge zeigt `[_, _, ..]`.
Spec 09 Regel 5, acht Fälle, alle rot gegen S7b2b. Vier Mutanten in drei Läufen (drei hätten
denselben Fall getroffen), alle wie vorhergesagt; ein Lauf griff erst nicht, weil `fmt` eine
Zeile des Ankers umgebrochen hatte. **Gefunden in der eigenen Arbeit:** das Aufräumen aus S7b2b
löschte aus `instances` auch Typinstanzen (Schlüssel `type …`, Werte Typindizes), sobald ein
Typindex über der Funktionszahl lag — `Box<S299>` gab es dann zweimal (`SEM0001`); ein Test mit
300 Typen war rot, ist es nach dem Fix nicht mehr. Tests 353 → 354, Fälle 362 → 370.

**S7b, Abschluss (2026-10-30).** Listen sind gebaut: das native Objekt mit Slots je Element,
Literale, Index mit `^n`, Slices mit offenen Enden, die Methoden von Lyric 5s `List` (in Script
über `extend<T> T[]`, vergleichende je Elementtyp synthetisiert), `+`, `*`, `in`, `==`, `for` mit
Lyric 5s Änderungspanik, das leere Literal über die erste Verwendung, `e.suppressed()`, Muster.
Mit Uhr woanders: `Index<K>`/`IndexSet<K>`, `FromArrayLiteral<T>`, eine Liste als Interfacewert
und `typeOf([1, 2])` mit den generischen Interfaces (**S7c**, P18); die vergleichenden Methoden
über einem Typparameter mit `Equatable` als Interface (**S7d**); `sort` mit den Iteratoren
(**S7c**). Gefunden über den Teil-Meilenstein: der erfundene „nachgeschobenes Element wird
besucht“-Satz von S7b1 (Lyric 5 paniert), veraltete Funktionen nach dem ersten Durchlauf von 03
Leer (seit S3b/S3h), die fehlenden generischen Interfaces (seit S3), der Runner, der
`stderr-has:` in Ablehnungen überging. 354 Tests, 370 Fälle; Bytecode-Format 23.

**S7c, geteilt (2026-10-30).** S7c trägt jetzt die generischen Interfaces (P18) vor den Iteratoren;
fünf Teile, jeder braucht den vorigen.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S7c1 Generische Interfaces** | `interface I<T> { … }` (Lyric 5 §5): Typparameter am Interface, Instanzen `I<int>` als eigene Interfaces mit eigener Tabelle, Konformanz `:: [I<int>]` am Typ und im Extend-Block, Constraints `T :: [I<int>]`, `I<int>` als Wert (Interfacewert), Defaults über `T`; Objektsicherheit wie für `Self` | Konformanzfälle |
| **S7c2 Index und Literal** | `Index<K>`/`IndexSet<K>` in der Prelude: `x[k]`, `x[k] = v`, `x[k] op= v` auf eigenen Typen (03 Index), Objekt und Schlüssel einmal ausgewertet; `FromArrayLiteral<T>` mit `fromArrayLiteral` (Namensregel Spec 03 Regel 14) | Konformanzfälle |
| **S7c3 Werte ohne Deskriptor** | eine Liste als Interfacewert (Deskriptor `T[]`, Tabelle des `List`-Eintrags je Element, `is int[]`, Debug über `Any`), Konformanzen `extend<T> T[] :: [I]`; Tasks, Koroutinen, Kanäle als Interfacewerte (Uhr aus S6) | Konformanzfälle |
| **S7c4 Iteratoren** | (aus S7c3: Tasks, Koroutinen, Kanäle und Listen eines Typparameters als Interfacewerte) `Iterator { type Item; fn next(): ?Item }` ohne Fehlertyp (05), `Iterable`, `FromIterator<T>`, `collect()`; `for` über jedes Iterable, `Closeable`-Iteratoren geschlossen (05 E7); `T[] :: Iterable` mit der Änderungspanik; `Coroutine :: Iterator` | Konformanzfälle |
| **S7c5 Vergleiche und Operatoren** | (05 D6, ohne Uhr seit S3 — P19) `Equatable`, `Ordered` (`?Ordering`), `TotalOrder` als Prelude-Interfaces, synthetisiert für Structs, Enums und Tupel, deren Felder es sind (03 Eq; `float :: TotalOrder`), `==`/`<` … über sie, die vergleichenden Listen-Methoden über einen Typparameter; Operator-Interfaces `Add<Rhs = Self> { type Out = Self }` …, `Neg`, `Contains<T>` (`in`, `!in`), `+=` abgeleitet, `++`/`--` als Ausdrücke; gemischte Arithmetik über eingebaute Konformanzen (03 Mix) | Konformanzfälle |
| **S7c5d Mehrere Instanzen** | (aus S7c5c, 05 Regel 13) mehrere Instanzen eines generischen Interfaces an einem Typ (Lyric 5 05 §3 Regeln 4–5: Mitglieder je Block, `SEM0122`; nebeneinander je Instanz), Antworten je Konformanz-Instanz (§8 Regel 3), die eingebauten gemischten Konformanzen (`int :: Add<float>`, 03 Mix) | Konformanzfälle |
| **S7c6 `std.iter`** | `Range<T>` als Wert (`let r = 1..5`, `x in r`, `r.iter()` — die NYI-Uhr zeigte auf S3, gefunden in S7c5c3), die Adapter von Lyric 5s `iter` in Script, die Listen-Methoden darüber (`map`, `filter`, `sortedBy`, `retain` …), `sort` nativ über `TotalOrder` mit Kostenregel; der Platzhalter `_` unter Typargumenten (Lyric 5 §9.2 Regeln 4–5, §9.3 Regel 2) | Konformanzfälle; Kostenregel für `sort` |
| **S7c6a Bereiche als Werte** | `Range<T>` und `RangeInclusive<T>` über `int` und `char` in der Prelude (Lyric 5 12 Iteration: `Iterator` und `DoubleEnded`, `start`/`end` veränderlich, ein Bereich aus `char` ohne die Surrogate, kein Wert über die Grenze des Typs), `a..b` und `a..=b` als Ausdruck ein solcher Wert — `for` über das Literal bleibt die native Schleife —, `x in r` über `Contains<T>`, `r.iter()`; `DoubleEnded { fn nextBack(): ?Item }`, `Iterator.sizeHint()` mit dem Default `(0, null)`; `ListIter` von beiden Enden | Konformanzfälle |
| **S7c6b Adapter und Terminatoren** | `std.iter` als Script-Modul (`std/iter.lyrs`), das der Lader mit der Prelude lädt (Lyric 5 04 Regel 5: seine Blöcke reichen jedes Modul, die Typen werden importiert, wo sie stehen); Blanket-Blöcke über `I :: [Iterator]` mit den Adaptern als Klassen unter Lyric 5s Namen (`MapIter`, `FilterIter`, `TakeIter` …, `enumerate`, `zip`, `chain`, `flatMap`, `flatten`, `scan`, `peekable`, `rev`, `stepBy`, `dedup` …) und den Terminatoren (`count`, `fold`, `reduce`, `first`, `last`, `nth`, `any`, `all`, `none`, `find`, `position`, `forEach`, `toArray`, `minBy`, `maxBy`; je Element-Art `sum`, `product`, `min`, `max`, `join`, `average`; `chunks`, `windows`, `partition`, `sorted`, `sortedBy`) — ohne `throws` (12 Src); was eine `Map` oder ein `Set` baut (`groupBy`, `toMap`, `toSet`), mit S7d | Konformanzfälle; Kaltstart gegen P21 gemessen |
| **S7c6c `Clone`, `Default`, Listen-Methoden, `sort`** | Synthese von `Clone` und `Default` (Script 09 Syn, ohne Uhr — P23; `Clone` nur für Klassen sinnvoll, 05 D13), `cycle()` über einen `Clone`-Iterator; die Methoden von Lyric 5s Array und `List` an `T[]` (`map`, `filter`, `retain`, `sortedBy`, `reverse` …), `sort()`/`sortBy` nativ über `TotalOrder`, stabil | Konformanzfälle; Kostenregel für `sort` |
| **S7c6d Platzhalter `_`** | `_` unter Typargumenten (Lyric 5 §9.2 Regeln 4–5, §9.3 Regel 2): `f<_, int>(x)`, `let xs: List<_> = …`, die Stelle bindet, was sie offen lässt | Konformanzfälle |

**S7c1, geteilt (2026-10-30).** **S7c1a** generische Interfaces ohne `Self` und ohne Defaults;
**S7c1b** `Self` in einem generischen Interface (seine Mitglieder generisch über die Parameter
und `Self` zugleich) und Default-Mitglieder über `T` — beides brauchen `FromArrayLiteral<T>`
(statisch, gibt `Self`) und `Index<K>` (`Self.Output`).

**S7c1a, Ergebnis (2026-10-30).** `interface I<T, …>` deklariert Typparameter (mit Constraints
wie eine generische Funktion); seine Mitglieder sind generisch über sie wie die Methoden eines
generischen Typs. `I<int>` — in einer Konformanz, einem Constraint, als Elternteil oder als Typ
eines Werts — ist eine Instanz über `typeInstance`, ein Interface eigenen Rechts mit den Slots der
Vorlage; Eltern einer Instanz werden bei Bedarf an ihren Argumenten gebildet (`parentsOf`), weil
eine Instanz vor den Eltern der Vorlage entstehen kann. Eine Konformanz prüft die Signaturen an den
Argumenten der Instanz; ein Aufruf über einen `I<int>`-Wert oder ein `T :: [I<int>]` belegt die
Typparameter des Mitglieds mit den Argumenten der Instanz, die es deklariert (`memberBinds`).
Ein generischer Typ konformiert an seinen eigenen Parametern (`class Cell<T> :: Store<T>`), jede
Instanz an ihren Argumenten (`ifaceAt`). Gefunden beim Bauen: die Typparameter einer generischen
Funktion wurden an einer zweiten Stelle nur über den Namen aufgelöst; `Source<T>` in einer
generischen Funktion fällt über die Abkürzung „eigene Parameter“ auf die Vorlage zurück — die
Vorlage steht darum für sich selbst an ihren Parametern. Spec 05 Regel 15, fünf Fälle, alle rot
gegen S7b. Vier Mutanten in zwei Läufen, alle wie vorhergesagt. Fälle 370 → 375.

**S7c1b, Ergebnis (2026-10-30).** Ein Mitglied eines Interfaces, das über `Self` generisch ist,
nimmt `Self` zuerst und die Parameter des Interfaces danach (`selfFirst`) — so bleiben `Self =
Param(0)` und alle Stellen, die es so belegen, gültig; ein Aufruf belegt `[Self] ++ Argumente
der Instanz` (`bindsOf`), an allen acht Stellen, die vorher nur `[t]` kannten. Ein Default über
`T` wird je Konformer an den Argumenten seiner Instanz kopiert: `conform()` merkt sich je Slot
die Argumente (`slotArgs`), `tableSelf`/`tableInstance` kopieren damit (`selfCopyIn`), auch für
die Instanzen eines generischen Konformers; auf dem Konformer selbst liest eine Instanz die
Interfaces ihrer Vorlage an ihren Argumenten (`ifacesOf`). Der `Self`-Constraint eines Mitglieds
nennt die Vorlage: eine Instanz zählt als Konformanz zu ihr (`isOf`). Gefunden: ein Anker, dessen
Ersatz anderswo schon stand, hätte das Patch-Skript als erledigt übersprungen — der Trockenlauf
fing es. Spec 05 Regel 15 ergänzt, zwei Fälle, beide rot gegen S7c1a. Drei Mutanten in zwei
Läufen, alle wie vorhergesagt. Fälle 375 → 377. **S7c1 fertig** (P18 gebaut).

**S7c2, Ergebnis (2026-10-30).** Die Prelude deklariert `Index<K>` (`type Output`, `fn
index(k: K): Self.Output`), `IndexSet<K> :: Index<K>` (`fn setIndex(k: K, v: Self.Output)`) und
`FromArrayLiteral<T>` (`static fn fromArrayLiteral(items: T[]): Self`, das Mitglied nach der
Namensregel von Spec 03 Regel 14). `x[k]` auf einem eigenen Typ ist ein Methodenaufruf
`index` — damit gelten alle Wege: am Typ, über einen Constraint, über einen Interfacewert —,
`x[k] = v` ist `setIndex`, `x[k] op= v` hält `x` und `k` in verborgenen Lokalen; was kein
`Index` ist, `SEM0007` (Lyric 5s Nummer und Bedeutung, der Katalogeintrag erweitert), was kein
`IndexSet`, `SEM0019`. Ein Listenliteral an einer Stelle, deren Typ `FromArrayLiteral<T>`
ist, wird als Liste von `T` an dessen `fromArrayLiteral` gegeben; über einen Typparameter mit
der Instanz aus seinen Constraints (`instanceFor`). **Gefunden beim Bauen:** assoziierte Typen
in einem generischen Interface wurden an der Instanz gelesen (`assocNames`, Schranken,
Defaults, das Interface eines `Ty.Assoc`) — jetzt an der Vorlage; erst damit trägt `Index<K>`
sein `Output`. Spec 03 Regel 14, 08 Regel 4; vier Fälle, alle rot gegen S7c1b. Drei Mutanten
in einem Lauf, alle wie vorhergesagt. Fälle 377 → 381.

**S7c3, Ergebnis (2026-10-30).** Eine Liste ist ein Interfacewert in einer Box wie ein Skalar oder
ein String; der Typ der Box ist ein Eintrag je Elementtyp, eine Instanz des `List`-Eintrags
(`entryOf`), mit eigener Tabelle — `Any`, `x is int[]`, die Debug-Form über die Tabelle — und
`extend<T> T[] :: [I]` macht jede Liste zu einem `I`, als Wert und über einen Constraint.
**Gefunden beim Bauen:** die Box eines eingebauten Typs hatte nur für `string` einen
Referenzslot (die Box einer Liste brachte die VM zum Absturz); ein generischer Unboxer hielt
seinen Rumpf in `body` statt in `template` (seine Kopien waren leer); `memberCallOn` rief die
generische Methode einer Liste ohne Kopie; Extend-Blöcke auf `T[]` meldeten ihre Konformanzen
nie an. Eine Liste eines Typparameters als Interfacewert braucht ihren Deskriptor zur Laufzeit —
mit **S7c4**, wohin auch Tasks, Koroutinen und Kanäle als Interfacewerte gehen: `Coroutine ::
Iterator` zieht deren Methoden in die Prelude, erst dann tragen ihre Tabellen. Spec 03 Regel 16,
05 Regel 12; zwei Fälle, beide rot gegen S7c2. Vier Mutanten in drei Läufen, alle wie
vorhergesagt; ein fünfter (der Referenzslot der Box) zeigte sich beim Bauen. Fälle 381 → 383.

**S7c4, geteilt (2026-10-30).** **S7c4a** `Iterator`, `Iterable`, `for` über beide, `T[] ::
Iterable`; **S7c4b** `Coroutine :: Iterator` und Tasks, Koroutinen, Kanäle als Interfacewerte —
ihre Methoden wandern dafür als Funktionen über Intrinsics in die Prelude; **S7c4c**
`FromIterator<T>` mit `collect()` (ein generisches statisches Mitglied eines Interfaces, das
über `Self` generisch ist — seit S3i NYI), die Blanket-Blöcke (`extend<I :: [Iterator]> I ::
[Iterable<Iter = I>]`, 05 Regeln 6–9) und Listen eines Typparameters als Interfacewerte.

**S7c4a, Ergebnis (2026-10-30).** Die Prelude deklariert `Iterator` (`type Item`, `fn next():
?Self.Item`, ohne Fehlertyp — 05) und `Iterable` (`type Iter :: [Iterator]`, `fn iter():
Self.Iter`). `for (x in e)` über ein `Iterator` ist `while (let x = e.next())` über `e`, einmal
gehalten, über ein `Iterable` über dessen `iter()`; ist der Iterator ein `Closeable`, schließt
ihn ein `defer` an jedem Ausgang (05 E7); sonst `SEM0007`. Jede Liste ist ein `Iterable`
(`extend<T> T[] :: Iterable` mit `ListIter<T>`, das nach einer Längenänderung wie die Schleife
paniert). **Gefunden beim Bauen:** `classifyInterfaces` löste jeden Interfacenamen im Modul des
letzten Items auf — ein eigenes `Iterator` des Skripts bekam die Klassifizierung der Prelude, die
Prelude brach (seit S3i, latent, bis die Prelude ein Interface trug, das Skripte selbst
schreiben); ein generischer Extend-Block trug die Antworten seiner assoziierten Typen nie ein;
die Debug-Form eines `T[]`-Felds in einem generischen Typ war NYI — jetzt eine Schleife am Ort.
Spec 03 Regel 16, 07 Regel 7; fünf Fälle, alle rot gegen S7c3. Vier Mutanten in einem Lauf, alle
gefangen; einer traf drei Fälle mehr als vorhergesagt (die S3i-Fälle schreiben ihr eigenes
`Iterator`, wie die Unit-Tests). Fälle 383 → 388.

**S7c4b, Ergebnis (2026-10-30).** `Coroutine<Y, R> :: Iterator` mit `type Item = Y`; ihre Methoden,
die eine Tabelle erreicht, sind jetzt Funktionen der Prelude über Intrinsics (`__coNext`,
`__coClose`, `__scopeClose` — dieselben Ops wie der statische Aufruf). Tasks, Koroutinen,
Scopes, Kanäle und Semaphore sind Interfacewerte: die VM hält sie ohne Deskriptor, also trägt
ihn eine Box wie bei Listen (S7c3; Kennung `vmHeld`, Box mit Referenzslot); `x is Task<int>`,
die Debug-Form `<Task>`. Damit die Tabelle des rohen VM-Objekts nie gefragt wird, sind solche
Typen keine geteilte Form: jede Instanz bekommt ihre Kopie. Die Pins aus S6 („kein
Interfacewert“) retirieren mit ihrer Regel: zwei Unit-Zusicherungen erwarten jetzt keinen
Fehler, ein Konformanzfall entfällt. Spec 10 Regeln 8 und 19, die Abweichung zurückgezogen;
zwei Fälle, beide rot gegen S7c4a. Vier Mutanten in drei Läufen, alle wie vorhergesagt.
Fälle 388 → 389.

**S7c4c, geteilt (2026-10-30).** Vor `FromIterator<T>` (ein generisches statisches Mitglied) und
den Adaptern (`map<U>` …) fehlte die Grundlage: **S7c4c1** generische Methoden generischer
Besitzer; **S7c4c2** `FromIterator<T>`, `collect()`, die Blanket-Blöcke, Listen eines
Typparameters als Interfacewerte.

**S7c4c1, Ergebnis (2026-10-30).** **Lücke seit S3, ohne Uhr:** eine generische Methode eines
generischen Typs (`fn map<U>` in `Box<T>`) meldete „'T' names no type“ — die eigenen Parameter
ersetzten den Scope des Besitzers; generische Mitglieder eines Interfaces mit `Self` waren NYI
(S3i). Jetzt sind die Parameter des Besitzers zuerst — die eines generischen Typs, `Self` und die
eines Interfaces, die eines Extend-Blocks (`outerParams`) —, die eigenen danach; ein Aufruf belegt
die des Besitzers als Präfix, der Rest kommt aus den Argumenten. Die Deskriptoren einer Kopie
teilen sich auf (`fromThisAt`): die eines generischen Typs und `Self` vom Empfänger, die eigenen
und die eines generischen Interfaces als versteckte Parameter; eine Tabellenkopie ist darum
immer exakt (ein Aufruf über die Tabelle reicht keinen versteckten Deskriptor). Spec 03 Regel
12, 05 Regel 10; drei Fälle, alle rot gegen S7c4b. Drei Mutanten in drei Läufen, alle wie
vorhergesagt. Fälle 389 → 392.

**S7c4c2, neu geschnitten (2026-10-30).** `collect()` als Mitglied von `Iterator` hätte
`Iterator` zur reinen Constraint gemacht (ein generisches Mitglied, `SEM0126`), kein
`Iterator<Item = int>` mehr als Werttyp — Lyric 5 legt es darum in den Blanket-Block
`extend<I :: [Iterator]> I`. Die Blanket-Blöcke mit Mitgliedern (05 §13 Regel 7) gehen deshalb
in **S7c4c2**; ihre Konformanzen (Regeln 8–9), ihre statischen Mitglieder, ein Block auf einer
Instanz und Listen eines Typparameters als Interfacewerte in **S7c4c3**. Der Platzhalter `_`
unter Typargumenten (Lyric 5 §9.2 Regeln 4–5, §9.3 Regel 2) hat bisher keine Uhr: **S7c5**, wo
die Adapter viele Typargumente tragen.

**S7c4c2, Ergebnis (2026-10-30).** Die Prelude deklariert `FromIterator<T>` (`static fn
fromIter<I :: [Iterator<Item = T>]>(it: I): Self`), jede Liste ist eines ihres Elements, und
`collect<C :: [FromIterator<I.Item>]>()` steht im Blanket-Block über jedem Iterator. Dafür:
Lyric 5 §9.2 Regel 2 — der erwartete Typ bindet, was die Argumente offen lassen, ohne sie zu
überstimmen — und Regel 4 — Typargumente am Methodenaufruf, die eigenen nach denen des
Empfängers (`SEM0026` bei anderer Zahl); Blanket-Blöcke mit Mitgliedern, der Empfänger bindet
den Zielparameter, eine Fixierung die übrigen (`SEM0170` für einen, den nichts bindet,
`SEM0168` für ein vom Typ verdecktes Mitglied, `SEM0121` für zwei Blöcke eines Namens); ein
Interface-Mitglied mit eigenen Typparametern wird gegen das des Konformers geprüft (gleich
viele, gleich beschränkt, `SEM0042`) und über einen Typparameter für das Argument kopiert.
**Gefunden beim Bauen:** (1) **Lücke seit S3, ohne Uhr:** der Schlüssel der Instanzen und
Kopien war der angezeigte Name — jeder Typparameter hieß `T`, ein Typ nur bei seinem Namen:
`Pair<B, A>` und `Pair<A, A>` in einem Generic waren *eine* Instanz („expected B, found A“),
`Holder<a.Item>` und `Holder<b.Item>` aus zwei Modulen auch; jetzt `tyKey`, injektiv. (2) Die
Arität eines generischen Interfaces stand erst mit seiner Deklaration — zwei, die einander
nennen (`Iterator`, `FromIterator`), scheiterten; jetzt ein Vorlauf. (3) Eine generische
Konformanz der Listen (`T[] :: FromIterator<T>`) wurde nie am Element gelesen. (4) Ein
statisches Mitglied mit eigenen Typparametern lief in einer geteilten Kopie über die Tabelle,
deren Kopie das eigene `I` mit `Self` band (`Sum.build` gab 0, ein eigenes `fromIter` lief nie);
ein Constraint mit einem solchen Mitglied macht die Kopien jetzt exakt, wie assoziierte Typen.
(5) Die übrigen Methoden einer Koroutine erreichten ihre Prelude-Klasse nicht. Spec 03 Regeln
12, 16; 05 Regeln 12, 15; 07 Regel 7; zwölf Fälle, elf rot gegen S7c4c1 — der zwölfte hält das
`SEM0042` einer falschen Implementierung fest, das vorher für jede kam. Fünf Läufe mit sieben Mutanten: vier wie vorhergesagt; im fünften machte der alte Schlüssel auch `an_iterator_collects` rot — die Instanzen der Prelude selbst (`FromIterator` an verschiedenen Parametern) kollidierten, `collect` braucht den injektiven Schlüssel.
Fälle 392 → 404.

**S7c5/S7c6 und S7f, neu geschnitten (2026-10-30). Lücke seit S3, ohne Uhr (P19):** 05 D6
entscheidet die Operator-Interfaces (`Add<Rhs = Self> { type Out = Self }` …), `++`/`--` als
Ausdrücke, `+=` abgeleitet, `Equatable`, `Ordered`, `TotalOrder`, `Contains` und die Konversion
über `From`/`Into`; die S3f-Präzisierung schob die Operatoren „mit S3h“, S3h nahm sie nicht
auf, keine Zeile nannte sie. Da `sort` ein `TotalOrder` braucht und `Ordered :: [Equatable]`
ist, kommen die Vergleiche als Interfaces und die Operatoren als **S7c5** vor `std.iter`, das
**S7c6** wird; S7d behält Map, Set und `Hashable` (die Synthese von `Equatable` kommt mit S7c5).
`From`/`Into` gehen mit 05 §13 Regel 9 (ein Parameter, den nur die Konformanz nennt — ihr
einziger Nutzer, `extend<T, U :: [From<T>]> T :: [Into<U>]`) nach **S7f**, zu den Zahlen.

**S7c4c3, Zuschnitt (2026-10-30).** Blanket-Konformanzen (05 §13 Regel 8: der Block gibt `J`
jedem Typ, den seine Constraints zulassen — Constraints, Werte von `J` mit den Mitgliedern des
Blocks, Antworten aus der Fixierung der Konformanz, `extend<I :: [Iterator]> I ::
[Iterable<Iter = I>]` wie in Lyric 5; die Ausschlüsse `SEM0133`), statische Mitglieder eines
Blanket-Blocks, ein Block auf einer Instanz (`extend Box<int> { … }`, Regeln 1–2), Listen eines
Typparameters als Interfacewerte.

**S7c4c3, geteilt (2026-10-30).** **S7c4c3a** Blanket-Konformanzen und statische Mitglieder
eines Blanket-Blocks; **S7c4c3b** ein Block auf einer Instanz — die Instanzen teilen heute die
Methodentabelle der Vorlage, `extend Box<int> { … }` landet still auf jedem `Box<T>` —, Listen
eines Typparameters als Interfacewerte und die Werte eines Interfaces, das ein Blanket-Block
einer Liste, einem VM-gehaltenen generischen Typ oder einem nur bedingt erreichten gibt.

**S7c4c3a, Ergebnis (2026-10-30).** Ein Blanket-Block darf konformieren: er gibt das Interface
und seine Kette jedem Typ, den seine Constraints zulassen, die Signaturen am Ziel geprüft
(`SEM0042`, `SEM0020`), die assoziierten Typen im Rumpf oder per Fixierung in der Liste
beantwortet (`SEM0128`, `SEM0129`); `conformsTo` fragt die Blöcke, eine exakte Kopie ruft das
Mitglied des Blocks für den Typ, und jeder erreichte Typ bekommt das Interface, die Antworten und
die Mitglieder des Blocks in seine Tabelle — kopiert erst nach der Prüfung, in `tableSelf` bzw.
je Instanz in `tableInstance`. Ein Typ, der selbst zu einem Glied der Kette konformiert, und ein
zweiter Block für eine Kette sind `SEM0133`. Statische Mitglieder über den Typ und über einen
Typparameter. Die Prelude gibt jedem Iterator `Iterable<Iter = I>` wie Lyric 5. **Gefunden beim
Bauen:** (1) **seit S3i:** die Schranke einer Antwort wurde gefragt, bevor die übrigen
Konformanzen derselben Liste standen — `type Iter = Both` eines `Both :: [Iterator, Iterable]`
war `SEM0160`; (2) eine Tabellenkopie bei der Deklaration war leer (Rümpfe noch ungeprüft); (3)
ein VM-gehaltener generischer Typ ohne Tabelle hatte keine Antwort `Iter`, `C.Iter` blieb in
der Kopie offen, und der Codegenerator überging `TExpr.Unknown` still — die Schleife lief ewig;
jetzt bekommt jeder erreichte Typ die Antworten, und ein unaufgelöster Ausdruck paniert mit
`LYS-ICE0001`; (4) eine geteilte Kopie über einen nur bedingt erreichten Typ rief über eine
Tabelle ohne den Eintrag (ICE) — jetzt `NYI0001` mit Uhr S7c4c3b, wie ein solcher Wert. Spec 05
Regel 12, 07 Regel 7; fünf Fälle, alle rot gegen S7c4c2. Sechs Mutanten in drei Läufen: einer wie vorhergesagt; drei Fehlgriffe — ein Default lief über die Box-Tabelle des materialisierten Typs statt über die Blöcke; ein Ablehnungsfall prüft nur, dass seine Codes vorkommen, ein zusätzliches `SEM0160` bleibt dort unsichtbar; und die offene Antwort führte nicht zu `TExpr.Unknown`, sondern zur Kopie des **abstrakten** `next` — die Schleife hing weiter. Seitdem gibt `memberCallOn` für ein abstraktes Mitglied `TExpr.Unknown` (die laute Panik); die Wiederholung paniert wie vorhergesagt.
Fälle 404 → 409.

**S7c4c3b, Ergebnis (2026-10-30).** Ein Block auf einer Instanz (`extend Box<int> { … }`,
`extend int[] { … }`) gibt seine Mitglieder und Konformanzen dieser Instanz allein, am
Instanztyp geprüft (`ownMethods`, `instIfaces`; `SEM0012` anderswo, `SEM0133` neben einer
Konformanz der Vorlage). Eine Liste eines Typparameters ist ein Interfacewert: die Kopie legt
sie in die Box ihres Elements, eine geteilte Kopie macht den Deskriptor zur Laufzeit (`inst.t`
über `List<Any>`, `new.d`); `x is T[]` prüft gegen ihn. Ein Blanket-Block gibt seine
Konformanz mit Tabelle auch einer Liste, einem VM-gehaltenen generischen Typ und einem nur
bedingt erreichten (dort unter der Bedingung) — die NYI-Sperren von S7c4c3a sind weg.
**Gefunden beim Bauen:** (1) ein Block auf einer Instanz landete auf der Vorlage und wurde
gegen `T` geprüft (die Instanzen teilen die Methodentabelle); (2) **seit S3g:** ein generischer
Typ, mit Argumenten vor seiner Deklaration genannt, war `SEM0026` — ein Aritätsvorlauf wie für
Interfaces; (3) `fn f<T>(xs: T[]): Any = xs` kompilierte **still** zur Box des Vorlageneintrags
und stürzte zur Laufzeit ab — die NYI-Sperre in `coerce` war tot, `fit` boxte vorher; der
Deskriptor eines Listentyps war im Codegenerator immer `Any`; (4) ein Listeneintrag, den erst
eine Kopie machte, hatte keine Debug-Form; (5) **seit S3i:** der Laufzeit-Deskriptor einer
Instanz führte die bedingten Konformanzen der Vorlage ohne Bedingung — `Cond<int> is Named` war
`true`. Spec 03 Regeln 12, 16; 05 Regel 12; sechs Fälle, alle rot gegen S7c4c3a. Sieben Mutanten in vier Läufen, die Fälle alle wie vorhergesagt; bei einem (der Listendeskriptor wieder `Any`) stimmte der Mechanismus nicht — statt `false` paniert der Lauf, `inst.t` über einen Deskriptor ohne Argumente.
Fälle 409 → 415. Damit ist **S7c4** fertig.

**S7c5, geschnitten (2026-10-30).** Nach Lyric 5 05 §12 (Script 05 D6, 03 Mix): **S7c5a**
`Equatable` als Interface — `==` über einen Typparameter, das eigene `equals`, Klassen über
`:: Equatable` oder `:: Identity`, die vergleichenden Listen-Methoden über `T`; **S7c5b**
`Ordered`, `TotalOrder` und `Ordering` (`float :: TotalOrder`, Fl), `<` … über sie, die
Synthese; **S7c5c** die Operator-Interfaces (`Add<Rhs = Self> { type Out = Self }` …, `Neg`,
die Bit-Operatoren), die Auflösung am rechten Operanden, `+=` abgeleitet, `++`/`--` als
Ausdrücke, `Contains<T>` für `in`, die gemischte Arithmetik über eingebaute Konformanzen.

**S7c5a, Ergebnis (2026-10-30).** Die Prelude deklariert `Equatable { fn equals(o: Self): bool }`
(eine reine Constraint) und die vergleichenden Listen-Methoden als Script-Quelltext,
`extend<T :: [Equatable]> T[]` — die synthetisierten `#indexOf`/`#dedup` und der eigene Weg von
`in` sind weg, `x in xs` ist `xs.contains(x)`. Ein Struct, ein Enum, ein Tupel, eine Liste, ein
Optional sind `Equatable`, wenn ihre Teile es sind; eine Klasse über `:: Equatable` (ihr
`equals`, sonst feldweise) oder `:: Identity`. `==` eines Typs, der einen Typparameter nennt,
wartet als `GenericEq` auf die Kopie und vergleicht dort mit der einen Gleichheit, die es gibt;
ein Parameter unter `Equatable` wird dafür nie geteilt (wie unter assoziierten Typen). Das eigene
`equals(o: Self): bool` eines Typs ruft `==`, `x.equals(y)` ist `x == y`, wo der Typ keins hat.
**Gefunden beim Bauen (seit S3g):** ein Initialisierer eines generischen Typs an einem Parameter
`Box<T>` wurde gegen das offene `T` geprüft („expected T, found int“) — die Vorlage bei ihren
eigenen Parametern zählte nicht als „nennt einen Parameter“. Spec 05 Regel 8, 03 Regel 16; vier
Fälle, alle rot gegen S7c4. Sechs Mutanten in fünf Läufen: vier wie vorhergesagt; im ersten (kein `GenericEq`) wurde auch ein S7b-Fall rot — die Listen-Methoden der Prelude vergleichen selbst über `T`, das hatte die Vorhersage übersehen.
Fälle 415 → 419.

**S7c5b, Ergebnis (2026-10-30).** Die Prelude deklariert `Ordering`, `Ordered :: Equatable`
und `TotalOrder :: Ordered` (reine Constraints) und gibt beide `int`, `char`, `string` und
`float` als Script-Blöcke wie Lyric 5s `core` — `float` total geordnet (Fl) über den neuen
Native `float.orderKey` (die Bits, bei gesetztem Vorzeichen die übrigen umgedreht; Format 24).
`<`, `<=`, `>`, `>=` eines anderen Typs lesen sein `compare` (`null` macht alle vier falsch),
über einen Typparameter in der Kopie (`GenericCompare`, das `GenericEq` von S7c5a). Ein Typ, der
`Ordered` oder `TotalOrder` ohne das Mitglied aufführt, bekommt es synthetisiert,
lexikographisch, ein Enum zuerst nach der Variantenposition; seine Teile werden geprüft,
sobald alle Konformanzen stehen (`SEM0020`, einmal je Typ). Spec 05 Regel 16; drei Fälle, alle
rot gegen S7c5a. Sechs Mutanten in vier Läufen, die Fälle wie vorhergesagt; im ersten Lauf deckte ein Mutant (der `compare`-Weg für `<`) auch den Zweig über Typparameter ab und überdeckte damit den Native-Mutanten — der lief allein nach und scheiterte wie vorhergesagt.
Fälle 419 → 422.

**S7c5c, geschnitten (2026-10-30). Lücke ohne Uhr (P20):** Standardwerte für Typparameter
(Lyric 5 03 §9.1 Regel 5, T18: `interface Add<Rhs = Self>`, `class Map<K, V, H =
DefaultHasher>`) sind im Script-Design 03 („Generics: … Default-Typargumente, `_`“) übernommen,
die Spec zog nur §9.1 Regeln 1–3 nach, keine Zeile nannte sie; `interface Add<Rhs = Self>` ist
heute `PAR0004`. Und ein Typ hält in Script einen Namen einmal (05 Regel 13): zwei `mul` — eines
für `Mul`, eines für `Mul<float>` — und zwei Antworten `Out` gibt es erst mit Lyric 5 §3 Regeln
4–5 und §8 Regel 3 (05 Regel 13 nannte nur „S7“). Darum: **S7c5c1** Standard-Typargumente;
**S7c5c2** die Operator-Interfaces (`Add<Rhs = Self> { type Out = Self }` …, `Neg`, die
Bit-Operatoren, `Shl<Rhs = int>`), die Operatoren eigener Typen über sie nach dem statischen Typ
des rechten Operanden — eine Instanz je Operator-Interface und Typ —, `+=` abgeleitet, Generika
über `T :: [Add<Out = T>]`, die Skalare in Prelude-Blöcken; **S7c5c3** `++`/`--` als Ausdrücke,
`Contains<T>` für `in`; **S7c5d** mehrere Instanzen eines generischen Interfaces an einem Typ
(Mitglieder je Block, `SEM0122`; nebeneinander je Instanz), Antworten je Konformanz-Instanz, die
eingebauten gemischten Konformanzen (`int :: Add<float>`, 03 Mix).

**S7c5c1, Ergebnis (2026-10-30).** Ein Typparameter darf einen Standardwert tragen (`= T` nach
seinen Constraints); eine Verwendung mit weniger Argumenten — eines Typs, eines Interfaces, an
einem Aufruf, einer Methode — nimmt die nachfolgenden, gelesen, wo das Generic deklariert ist:
seine früheren Parameter die Argumente, `Self` in einer Konformanz der Konformer, in einem
Constraint der Parameter (`V :: [Add]` ist `V :: [Add<V>]`); ein Extend-Block nimmt keine
(`SEM0026`). `Coroutine<Y>` ist jetzt das `R = void` der Prelude — der fest eingebaute
Sonderfall ist weg. **Gefunden über einen überlebenden Mutanten (seit S7c1):** `T :: [Combine<T>]` einer `fn f<T>` war die Vorlage selbst — `typeInstance` gibt sie für Argumente zurück, die wie ihre eigenen Parameter lauten —, und die erfüllt jede Instanz: ein `B :: Combine<int>` ging als `T` durch, der Aufruf las ein `B` als `int`; ein geschriebenes Interface ist jetzt immer eine Instanz. Spec 03 Regel 12; drei Fälle, alle rot gegen S7c5b. Drei Mutanten in drei Läufen: zwei wie vorhergesagt (der ohne Standardwerte traf alle 30 Fälle mit `Coroutine<X>` und 15 Tests); der dritte (das `Self` einer Konformanz) überlebte zuerst — wegen des Fehlers oben — und scheiterte nach dem Fix wie vorhergesagt.
Fälle 422 → 425.

**S7c5c2, Ergebnis (2026-10-30).** Die Prelude deklariert die Operator-Interfaces — `Add`, `Sub`,
`Mul`, `Div`, `Rem`, `BitAnd`, `BitOr`, `BitXor` mit `Rhs = Self`, `Shl`/`Shr` mit `Rhs = int`,
`Neg`, `BitNot`, je `type Out = Self` — und gibt sie den Skalaren als Script-Blöcke. Ein
Operator eines Typs des Programms ist der Aufruf über die Konformanz, die der statische Typ des
rechten Operanden wählt (`v * 2.5` → `Mul<float>`, ein `int`-Literal passt sich an), über einen
Typparameter durch den Constraint; `-a`, `~a` über `Neg`, `BitNot`; `a op= b` ist `a = a op b`,
der Empfänger eines Felds, eine Liste samt Index einmal gehalten, `Out` der Typ des Orts. Spec 05
Regel 17; vier Fälle, alle rot gegen S7c5c1. Vier Mutanten in zwei Läufen, alle wie vorhergesagt.
Fälle 425 → 429.

**Uhren nachgeschärft (2026-10-30).** NYI-Meldungen nannten abgelaufene Uhren: ein Bereich als
Wert „S3“ (jetzt S7c6), die Konstante eines Blanket-Blocks „S7c4c3b“ und ein generischer Block auf
anderem Ziel „S3i“ (beides gibt es in Lyric 5 §13 nicht: jetzt `SEM0124`), ein `[]` ohne Typ
„S7b2“ (Lyric 5 §9.2 Regel 3: jetzt `SEM0060`); die Mitglieder eingebauter Typen nennen S7d,
S7e oder S7f statt „S7“; ein toter `??=`-Zweig ist weg.

**S7c5c3, Ergebnis (2026-10-30).** `++` und `--` (Lyric 5 08 §6) auf einem Zahlenort — Variable,
Feld, Element einer Liste oder eines `IndexSet` —, `x++` der alte Wert, `++x` der neue, was zum
Ort führt einmal ausgewertet: auf Ausdrucksebene über die vorhandene Zuweisung `ort op= 1`. Die
Prelude deklariert `Contains<T>`, der Listen-Block ist eines; `x in xs` ist `xs.contains(x)` über
das `Contains<T>` des rechten Operanden, `x` zuerst ausgewertet (Lyric 5 §12 Regel 10 — Script
wertete seit S7b2a den Behälter zuerst aus). **Gefunden beim Bauen:** (1) **seit S7c1:** eine
bedingte Konformanz zu einer *Instanz* eines generischen Interfaces wurde unter der gefragten
Instanz gesucht, nie unter dem Interface des Blocks — keine Bedingung griff (`Box<int>` galt als
`Holds<int>` ohne `int :: Show`); (2) die Tabelle einer Instanz kopierte die Mitglieder einer
bedingten Konformanz, deren Bedingung sie nicht erfüllt; (3) `operatorMember` rief die
Block-Methode einer Liste ohne ihr Element. Spec 05 Regel 8, 08 Regel 5; sechs Fälle (zwei davon
für die Uhren), alle rot gegen S7c5c2. Sieben Mutanten in zwei Läufen, alle wie vorhergesagt.
Fälle 429 → 435.

**S7c5d, Ergebnis (2026-10-30).** Mehrere Mitglieder eines Namens und mehrere Instanzen eines
generischen Interfaces an einem Typ (Lyric 5 05 §3 Regeln 1, 4–5, §8 Regel 3, 08 §1.2), in drei
Schritten. (d1) Jede Instanz eines generischen Interfaces hat eigene Slots: eine Tabelle hält
`From<int>`s und `From<string>`s Mitglied auseinander, eine Instanz eines generischen Typs bekommt
die Slots ihrer Interface-Instanzen. (d2) Die Mitglieder eines Typs teilen einen Namen bei
verschiedener Anzahl, je Konformanz-Block (der unqualifizierte Aufruf `LYS-SEM0122`) oder je
Instanz (Wahl nach den Argumenttypen, `LYS-SEM0086`; zwei für eine Instanz `LYS-SEM0085`); ein
Lesen ohne Aufruf nimmt das, das der Funktionstyp der Stelle sagt (`LYS-SEM0089`). (d3) Eine
Antwort gehört ihrer Konformanz-Instanz: `extend V :: [Mul<float>] { type Out = float }` neben
`V :: [Mul]`, `T.Out` unter `T :: [Mul<float>]` liest sie; die Prelude gibt `int :: [Add<float>,
…]` und `float :: [Add<int>, …]` (03 Mix). **Gefunden:** (1) **seit S2d** weitete ein Default
keine Anzahl — `fn f(a)` neben `fn f(a, b = 0)` kompilierte (Lyric 5 08 §1.2 Regel 2); (2) beim
Bauen von d3 sickerte die Antwort eines Blocks typweit in andere Konformanzen (`int`s `Neg` nahm
`Add<float>`s `Out`); (3) Lyric-5-ICE bei `Map<string, Map<string, Ty>>` als Feld (lyric#612).
Ein Block auf einer Instanz hält ein Mitglied je Namen (P22, Uhr S7f). Spec 05 Regel 18, Regeln 13
und 17 verweisen darauf; sieben Fälle, sechs rot gegen S7c5c3 — der siebte hält eine Ablehnung
fest, die schon galt. Mutanten: vier Läufe, 437, 437, 441 und 440 von 442; drei Abweichungen von der Vorhersage, alle erklärt (eine bestehende Prüfung von `5.add(3)` und eine von `G.Output` mehr getroffen als vorhergesagt; die Kopien über Klassen und Structs rufen über die Tabelle, nicht über `memberFor`).
Fälle 435 → 442.

**S7c6, geschnitten (2026-10-30).** Lyric 5s Iteration (12 §Iteration) in vier Teilen: **S7c6a**
die Bereiche als Werte und die Protokoll-Ergänzungen (`DoubleEnded`, `sizeHint`), auf denen `rev`
und `collect` stehen; **S7c6b** `std.iter`, die Adapter und Terminatoren in Script — ein Modul,
das der Lader mit der Prelude lädt, weil Lyric 5s Blöcke jedes Iterators ohne Import reichen;
jedes Programm prüft es dann mit, der Kaltstart wird gegen P21 gemessen (über der Ratsche: das
Modul erst laden, wo ein Iterator ein Mitglied nicht findet); **S7c6c** die Synthese von `Clone`
und `Default`, die keine Planzeile hatte (P23) und die `cycle()` braucht, dazu die Listen-Methoden
und `sort` mit seiner Kostenregel; **S7c6d** der Platzhalter `_`. Was eine `Map` oder ein `Set`
baut (`groupBy`, `toMap`, `toSet`), geht mit S7d.

**S7c6a, Ergebnis (2026-10-30).** `a..b` und `a..=b` sind außerhalb eines `for`-Kopfes Werte von
`Range<T>` und `RangeInclusive<T>` der Prelude, `T` der Typ, den die Stelle nennt, sonst der der
ersten Grenze; über `int` und `char` `Iterable` durch `RangeIter<T>` und `RangeInclusiveIter<T>`
(beide Enden, Zeichen ohne Surrogate, kein Wert über die Grenze des Typs), über einem geordneten
Typ `Contains`; `for` über Grenzen aus `char` geht über den Wert. Dazu `sizeHint()` am `Iterator`
und `DoubleEnded`, der Listen-Iterator von beiden Enden. **Entschieden nach Empfehlung (P24):**
ein Bereich ist ein Wert, kein Iterator — Lyric 5s Struct mit `var`-Grenzen widerspräche 02 T7;
`r.next()` und `(0..n).map(f)` sind abgelehnt, `r.iter()` läuft ihn. **Gefunden:** (1) `internal`
wirkt in der Prelude nicht gegen das Programm — ihr `Step` heißt deshalb `__Step` wie ihre
übrigen eigenen Namen; (2) vor dem Commit, durch den eigenen Fall: `let f: Range<float> = 0..3`
nahm `T` von der ersten Grenze statt von der Stelle. Spec 07 Regel 8 mit Abweichung; fünf Fälle, alle rot gegen S7c5d.
Mutanten: drei Läufe, 444, 445 und 444 von 447; einer traf zwei Fälle mehr als vorhergesagt (dasselbe `for` über Grenzen, die kein `int` sind, stand noch in zwei der neuen Fälle).
Fälle 442 → 447.

**S7c6b, geteilt (2026-10-30).** **S7c6b1** die Adapter und das Laden von `std.iter`, **S7c6b2**
die Terminatoren — ihre Element-Arten brauchen Entscheidungen (`join` über `Display`, das mit S7e
kommt; `sum`/`product` über ein `Num`, das Script nicht hat).

**S7c6b1, Ergebnis (2026-10-30).** `std/iter.lyrs` mit den Adaptern von Lyric 5s `std.iter` als
Klassen (`map` … `rev`, ohne `cycle`), Blanket-Blöcke über jeden Iterator, `close()`
weitergereicht. Der Lader fügt das Modul dem Programm hinzu, wo ein Modul ein Mitglied dieser
Blöcke nennt (die Namen aus dem Modultext gelesen): immer geladen kostete es jedes Programm
(kaltes `hello` im Debug-Bau ~190 → ~330 ms), so nur die, die es erreichen können (P21).
**Gefunden:** (1) **seit S3g** nahm ein Initialisierer eines generischen Typs an einer Stelle, die
die Instanz nennt, keinen Feld-Default (`let h: Holder<int> = Holder { }` war `SEM0106`); (2) ein
unbekannter Name mit Typargumenten meldete `SEM0026` „takes 0 type arguments“ statt `SEM0011`;
(3) eine Instanz über einem Typparameter teilen alle Generics, die einen nennen — `I.Item` im
Feldtyp eines Adapters blieb offen, wo die Einschränkung des geprüften Generics es festlegt
(`settle`); (4) über einen Mutanten (jedes Programm lädt `std.iter`): ein Programm, das einen
Adapter nennt und über eine Tabelle druckt, baute die Debug-Form der Instanz, die die Signatur von
`flatMap` nennt — ihr Feld `?T.Iter` hatte keine (NYI); ein offenes Argument nimmt in der Kopie
die Form über die Tabelle. Spec 12 Regel 3 mit Abweichung; acht Fälle, sieben rot gegen S7c6a,
der achte gegen den WIP-Stand vor (4). Mutanten: vier Läufe, 449, 448, 440 und 441 von 454, dazu eine Wiederholung (453 von 455); Abweichungen von der Vorhersage: ein überlebender Mutant (`collect` hält beim ersten `null`, der Fall zog nie nach einem gescheiterten `takeWhile` — ergänzt), der Fund (4) und eine größere Reichweite, weil Teilnamen wie `.dedup` und `.reverse` das Modul in bestehende Fälle laden.
Fälle 447 → 455.

**S7c6b2, Ergebnis (2026-10-30).** Die Terminatoren von Lyric 5s `std.iter` in Script: `count`
… `windows`, `join` über jedes Element, wie `{x}` es schreibt (Scripts `Display` kommt mit S7e,
drucken kann jeder Wert schon), `sum`/`product`/`average` über `int` und `float` (P25: kein `Num`
in Script), `min`/`max` über `Ordered`; `sorted`/`sortedBy` mit `sort` in S7c6c. Dazu der Text
eines Werts vom offenen assoziierten Typ (`{x}` mit `x: I.Item`) in jeder Kopie: `TextOf`.
**Gefunden: seit S3i** nahm der Text eines Optionals oder Tupels in einer Kopie
(`fn show<T>(x: T) = f"{x}"` mit einem `?int`) eine Lokale des gerade geprüften Kontexts — der
Code-Generator panikte; jetzt eine Funktion je Typ. Spec 12 Regel 4 mit Abweichung; acht Fälle,
alle rot gegen S7c6b1. Mutanten: zwei Läufe, 460 und 458 von 463; einer traf zwei andere Fälle als vorhergesagt — der Fehler stürzt nur ab, wo die verirrte Lokale jenseits der Lokalen der Kopie liegt, darunter überschreibt er still einen ihrer Slots.
Fälle 455 → 463.

**S7c6c, geteilt (2026-10-30).** **S7c6c1** die Synthese von `Clone` und `Default` (Lyric 5 05
§14; Script 05 D13: `Clone` ist bei Klassen sinnvoll, ein Struct wird geteilt) mit den Skalaren,
Strings, Listen, Optionals und Tupeln als Konformern, `cycle()` über einen `Clone`-Iterator — der
Listen-Iterator und die Bereichs-Iteratoren klonen ihren Lauf, nicht die Liste; **S7c6c2** die
übrigen Glieder von Lyric 5s Array und `List` an `T[]`: die Sortierungen (`sort`, `sortBy`,
`sortByKey`, `sortUnstable`, stabil bis auf die letzte, nativ mit Kostenregel), `binarySearch`,
`partitionPoint`, `join`, `clone`, dazu `sorted`/`sortedBy` der Iteratoren und `List.of`/`from`/
`withCapacity`. `map`, `filter` und `retain`, die die Planzeile von S7c nannte, hat Lyric 5s
Array nicht — `xs.iter().map(f)` und `removeWhere` sind es; ein zweiter Weg wäre ein zweiter
Mechanismus für dasselbe.

**S7c6c1, Ergebnis (2026-10-30).** `Clone` und `Default` in der Prelude, synthetisiert wie
`Equatable`: `clone` kopiert die Wertteile und klont die Referenzteile (Objekt, Liste, darin
Optional und Tupel, Enum-Variante neu gebaut), `default` nimmt Initialisierer oder Typ-Default;
bedingt bei generischen Typen; `SEM0020`, `SEM0135`. `cycle()` über einen `Clone`-Iterator; der
Listen- und die Bereichs-Iteratoren klonen ihren Lauf. Die vier neuen Felder des Checkers stehen
in einer Klasse: Lyric 5s synthetisierte Debug-Form der Klasse mit 97 Feldern schachtelte über
ihre 192 Ebenen (`LYR-SEM0105`). **Gefunden:** (1) **seit S7c5a** ging ein synthetisiertes
Mitglied über eine Einschränkung auf einem Objekt — `a.equals(b)` von `T :: [Equatable]` — über
die Tabelle, die keins hält: `LYS-ICE0001`; (2) `memberCallOn` rief das Block-Mitglied einer Liste
ohne ihr Element (die Lücke, die S7c5c3 in `operatorMember` schloss). Spec 05 Regel 19, 12 Regel 3;
sechs Fälle, alle rot gegen S7c6b2. Mutanten: zwei Läufe, 465 und 466 von 469 — wie vorhergesagt.
Fälle 463 → 469.

**S7c6c2, Ergebnis (2026-10-30).** Die übrigen Glieder von Lyric 5s Array und `List` an `T[]`:
`sortBy`, `sortByKey`, `sort`, `sortUnstable` (eine stabile Merge-Sortierung in Script über einen
Puffer der Länge, `O(n log n)` Vergleiche; Listen aus `int`, `char`, `float` und `string` sortiert
die VM selbst — drei Natives, Format 25), `binarySearch`, `partitionPoint`, `join`,
`List<T>.new/of/from/withCapacity` (statische Aufrufe an `List<T>` gingen vorher gar nicht,
`SEM0013`), `sorted`/`sortedBy` der Iteratoren. **Kostenregel gemessen** (Debug-Bau, warmer
Cache, 100 000 `int`): die VM sortiert in ~40 ms; über ein Lambda in Script ~18 s — ~10 µs je
Vergleich, drei VM-Aufrufe (P26, Hebel ist S7j). Vom Vollauf vor dem Abschluss gefangen: ein
`join` im Listen-Block der Prelude schrieb `{x}` über `T` und belegte damit schon beim Prüfen der
Prelude den Debug-Slot — jedes Programm baute die Debug-Formen aller Typen (und stieß an die
NYI-Uhr der Form von `TaskStatus<void>`); `join` einer Liste entsteht jetzt am Aufruf. Spec 03
Regel 16, 12 Regel 4; sieben Fälle, alle rot gegen S7c6c1. Mutanten: zwei Läufe, 472 und 473 von 476 — wie vorhergesagt.
Fälle 469 → 476.

**S7c6d, Ergebnis (2026-10-30) — damit S7c6 fertig.** Der Platzhalter `_` unter den
Typargumenten eines Aufrufs, einer Methode, eines Initialisierers und eines Funktionswerts
(Lyric 5 03 §9.2 Regeln 4–5, §9.3 Regel 2, §9.4): die Inferenz füllt ihn aus den Argumenten,
den Feldern oder der Stelle; anderswo `SEM0117`. **Gefunden:** ein Initialisierer mit
geschriebenen Typargumenten (`Pair<int, string> { … }`, §9.3 Regel 1) parste in Script nicht, und
Scripts Spec nannte ihn nicht — mit dem Platzhalter, der in ihm steht, aufgenommen. Spec 03
Regel 12; drei Fälle, alle rot gegen S7c6c2. Mutanten: drei Läufe, 476, 476 und 477 von 479; zwei trafen auch den Ablehnungsfall, dessen `none<_>()` an denselben Stellen hängt.
Fälle 476 → 479.

**S7d, geschnitten (2026-10-30).** `Map` und `Set` nativ in der VM (12 Src), in
Einfügereihenfolge — ohne Rückrufe aus der VM in Script: die VM läuft in einer Schleife, ein
`hash` oder `equals` des Programms mitten in einer nativen Operation bräuchte einen geschachtelten
Lauf, den ein `yield` darin sprengt. **Entschieden nach Empfehlung (P27):** die VM hält die
Einträge in Einfügereihenfolge und eine Hash-Tabelle über sie, gibt zu einem Hash die Plätze der
Einträge mit diesem Hash; den Hash rechnet Script (synthetisiert oder eigen), die Gleichheit der
Kandidaten auch — Schlüssel aus `int`, `char`, `bool` und `string` vergleicht und hasht die VM
selbst, auf dem heißen Pfad ohne Aufruf. **S7d1** `Hashable` und `Hasher` in der Prelude (Lyric 5
12 §Hashing ohne `&`: der `Hasher` ist eine Klasse), automatisch für Structs, Enums und Tupel aus
hashbaren Teilen (03 Eq), `float` keins, Klassen über `Identity` mit einer Objektnummer (01 S8: keine
Adressen); **S7d2** `Map<K, V>` (die Tabelle in der VM, `m[k]` → `?V`, `m[k] = v`, `m[k] = null`,
das Map-Literal `["a": 1]` und `[:]` über `FromMapLiteral`, die Methoden von Lyric 5s `Map`, ihre
Iteratoren, `in`, Debug `{"a": 1}`, Gleichheit); **S7d3** `Set<T>` über die Schlüssel einer Map,
seine Methoden, `groupBy`/`toMap`/`toSet` von `std.iter`; **S7d4** `Deque` und `Heap` in Script
(12 Container).

**S7d1, Ergebnis (2026-10-30).** `Hashable :: Equatable { fn hash(h: Hasher) }` und die Klasse
`Hasher` in der Prelude — ein Hasher, SipHash-1-3 unter dem Schlüssel des Prozesses, das Mischen
nativ in der VM (Lyric 5s `DefaultHasher`; Script-`int` paniken beim Überlauf), Format 26. Structs,
Enums, Tupel und Optionals aus hashbaren Teilen hashen von selbst (03 Eq), Klassen über
`:: Hashable` oder als `Identity` über eine Objektnummer, die die VM beim ersten Hash vergibt (01 S8);
`float` und Listen nicht. **Gefunden:** `clone()` und `hash(h)` direkt an einem Tupel waren NYI —
die Haken der Synthese standen nur im Zweig der benannten Typen. Spec 05 Regel 20; fünf Fälle,
alle rot gegen S7c6d. Mutanten: drei Läufe, 482, 481 und 483 von 484 — wie vorhergesagt.
Fälle 479 → 484.

**S7d2, Ergebnis (2026-10-30).** `std.collections` mit `class Map<K :: [Hashable], V>` in Script:
die Einträge in Listen in Einfügereihenfolge (Schlüssel, Werte, Hashes, ein Lebend-Bit), die VM
hält nur den Index — zu einem Hash die Plätze (`ScriptIndex`, sechs Natives, Format 27); tote
Einträge werden verdichtet, wo es mehr als acht und mehr als lebende sind. Die Methoden von Lyric
5s `Map`, `m[k]`, `m[k] = v` und `m[k] = null` über `IndexSet`, `k in m` über `Contains`, drei
Iteratoren mit der Änderungspanik (`LYS-RT0016`), Gleichheit, `Clone`, `FromIterator`, das
Literal `["a": 1]`/`[:]` über `FromMapLiteral`, die Debug-Form `{"a": 1}` (über ein eigenes
`debug()`, das nur Typen der Prelude haben — `Debug` als Interface bringt S7e). Der Lader nimmt das
Modul in ein Programm auf, das `Map` nennt oder ein Map-Literal schreibt; seine Namen sind die der
Prelude. Dazu `for (P in e)` mit einem Muster, das nicht scheitern kann (Lyric 5 07 §2 Regel 2),
und `Map.new()` über den Typ der Stelle (Lyric 5 03 §9.2 Regel 6). **Abweichung von P27:**
Schlüssel aus `int`, `char`, `bool` und `string` gehen denselben Weg wie alle — Script hasht und
vergleicht; ob der Weg allein durch die VM sich lohnt, misst P21 in S7k. **Gefunden, fünf Fehler
früherer Slices, vier davon still:** (1) ein Ausdrucksrumpf ohne Wert, `fn say(s: string) =
println(s)`, lief nie — Funktionen und Methoden, seit S2d; (2) `==` über das eigene `equals` eines
generischen Typs rief es ohne die Typargumente der Instanz und antwortete falsch, seit S7c5a; (3)
eine bedingte `Equatable`-Konformität galt auch, wo die Argumente die Bedingung nicht erfüllen —
`Box<C> == Box<C>` lief —, seit S7c5a; (4) die geschriebenen Typargumente eines statischen
Aufrufs, `Box<string>.none()`, fielen weg (`LYS-SEM0060`), seit S6d1; (5) `let P { x, y } = p`
wurde als „kann scheitern“ abgelehnt, seit S3d. **Uhr:** `import std.collections { Map }` → S7d4
(P28). Spec 12 Regel 5, 03 Regeln 4, 8, 12 und 14, 05 Regel 8, 07 Regel 9, 09 Regel 2; vierzehn
Fälle, alle rot gegen S7d1. Mutanten: drei Läufe, 495, 494 und 495 von 498 — je genau die vorhergesagten Fälle; den Fall zweier Schlüssel eines Hashes gab es erst, als die Vorhersage zeigte, dass sonst kein Fall den zweiten Platz unter einem Hash erreicht.
Fälle 484 → 498.

**S7d3, Ergebnis (2026-10-31).** `class Set<T :: [Hashable]>` in `std.collections` über die
Schlüssel einer `Map<T, bool>`, wie Lyric 5 sie baut, in Einfügereihenfolge: `new`, `of`,
`withCapacity`, `insert` und `remove` mit ihren Antworten, `contains` und `in`, die sieben
Mengenoperationen als Methoden, `Iterable` über `MapKeysIter` — die Änderungspanik nennt jetzt die
Sammlung, Lyric 5s Text „Map: …“/„Set: …“ —, `FromArrayLiteral` (`let s: Set<int> = [1, 2]`),
`FromIterator`, Gleichheit, `Clone`, Debug `{1, 2}`. `groupBy`, `toMap` und `toSet` als
Blanket-Blöcke in `std.collections`, wo Lyric 5 sie hat (nicht in `std.iter`); der Lader nimmt das
Modul auch bei den Wörtern `Set`, `groupBy`, `toMap` und `toSet` auf. **Gefunden, zwei Fehler
früherer Slices:** (1) im generischen Rumpf bekam ein Argument keinen Typ von der Stelle, wo das
Typargument des Empfängers die eigenen Parameter des Rumpfs nennt — `m.getOr(1, [])` einer
`Map<int, T[]>` war `LYS-SEM0060`, seit S7c5a (ein Mutant, der genau das schrieb, prüfte nicht;
so fiel es auf); (2) die Debug-Form eines generischen Typs, dessen Argument eine Liste eines
offenen Parameters ist (`Box<T[]>` in einem generischen `k`), brachte den Codegenerator zum
Absturz: die Kopie baute die Schleife über die Liste mit Locals eines fremden Kontexts, seit S7c4a.
Behoben für Argumente, deren Werte Objekte sind; **offen, Uhr S7d4:** bei `T = int` fragt die
geteilte Kopie die Tabelle einer rohen `int`-Liste, die keine hat — `LYS-ICE0001` zur Laufzeit
statt beim Übersetzen. Spec 12 Regel 6; zehn Fälle, neun rot gegen S7d2 — `gathering_refused`
grün, wie vorhergesagt: dort fehlten die Glieder ganz, die Ablehnung ist dieselbe; er bleibt für
die Mutanten. Mutanten: A 504 und B 504 von 506, C nach dem Fund (1) 505 von 508 — je genau die vorhergesagten Fälle; Cs erster Lauf (493) war ein Mutant, der nicht prüfte.
Fälle 498 → 508.

**S7d4, Ergebnis (2026-10-31) — damit S7d fertig.** `class Deque<T>` als Ring wie Lyric 5s (Plätze
`(?T)[]`, `head`, `count`, Verdopplung ab 8): `pushBack`/`pushFront`, `popFront`/`popBack`,
`peekFront`/`peekBack`, `d[i]` über `Index<int>` (nie geschrieben, eine Panik außerhalb mit dem
Text der Listen), `Iterable` mit der Änderungspanik „Deque: …“, Gleichheit, `Clone`,
`FromArrayLiteral`, `FromIterator`, Debug `[1, 2]`; `class Heap<T :: [TotalOrder]>` als
binärer Min-Heap, `Heap.of` nach Floyd, Debug wie die Liste, die er hält. P28 gebaut:
`import std.collections { Map, Set, List, Deque, Heap }` nennt die Namen der Prelude, `{ Map as
Dict }` unter eigenem Namen, ein fremder Name `LYS-RES0004`, das ganze Modul `LYS-RES0003`; der
Lader nimmt das Modul dann auf. Der offene Fall aus S7d3 behoben: die Debug-Form einer Instanz,
deren Argumente die Parameter des umgebenden Rumpfs nennen (`Box<T[]>`), ging als eigene,
nicht-generische Funktion — gebaut für Objekte, von `k<int>` mit einer `int`-Liste gerufen; jetzt
die Vorlage, für die Argumente kopiert, wie bei jedem generischen Typ. Abgeglichen: `Deque.of` und
`Deque.clear`, die Lyric 5 nicht hat, wieder heraus. Spec 12 Regeln 5 und 7; acht Fälle, alle rot
gegen S7d3. Mutanten: A 514, B 513, C 514 von 516 — je genau die vorhergesagten Fälle; A erst im zweiten Lauf: ein `head`, den das Wachsen stehen ließ, überlebte, weil der Deque-Fall nach dem Wachsen nur die Enden las — er druckt jetzt die ganze Deque.
Fälle 508 → 516.

**S7e, geschnitten (2026-10-31).** Strings nach 12 Src: die Operationen nativ in der VM, als dünne
Adapter über Lyric 5s `string`; die API in der Prelude als `extend string { … }` mit Lyric 5s Namen
und Formen (`string` statt `StringView`, `T[]` statt `Slice`, keine `throws`-Klauseln); die
Format-Logik in Script. **S7e1** die Glieder von `string` und `char`: `length()` in Bytes,
`isEmpty()`, `s[i]` das Zeichen ab Byte `i` (`Index<int>`), `s[a..b]` ein neuer String, `chars()`,
`charIndices()`, `charCount()`; `Pattern` über einen String und ein `char` mit `contains`,
`startsWith`, `endsWith`, `find`, `rfind`, `count`, `stripPrefix`, `stripSuffix`, `replace`,
`replaceN` und `trimMatches…`; `trim…`, `isBlank`, `toUpper`/`toLower`, `padStart`/`padEnd`,
`s * n`, `string.fromChars`; die Glieder von `char` (`isDigit` … `toDigit`, `char.fromDigit`).
**S7e2** die Iteratoren `split`, `splitN`, `splitOnce`, `matches`, `lines`; `Parse` und
`ParseError`, Zahlen aus Text (`int.parse(s)`, `s.parse<int>()`); dazu Blöcke auf Funktionstypen,
Optionals und Tupeln (Lyric 5 05 §13 Regel 6 — Scripts Spec nahm nur die Regeln 1–4, gebaut waren
Listen allein; seit S7e1 abgelehnt statt still verschluckt) und damit `fn(char) -> bool` als
`Pattern`. **S7e3** `Display` und `Debug`
als Prelude-Interfaces (Lyric 5 05 §14, 12) mit `StringBuilder`: `{x}` über `Display`, sonst über
`Debug` (03 Eq); die synthetisierte Debug-Form wird die Konformanz zu `Debug`, das eigene
`debug()` der Prelude-Typen (die Brücke aus S7d2) ihre; `join` über `Display`. **S7e4**
Formatangaben in f-Strings (`{n:>6}`, `{x:.2}`, `{x:?}`; `Format`) und `std.fmt.format` — dazu
**variadische Parameter** und `xs...` (Lyric 5 08 §1): Lyric 5 hat sie, Scripts Spec übernimmt
§8 ohne Abweichung, der Plan hatte keine Zeile, also keine Uhr; jetzt S7e4, wo `format` sie
braucht. `toBytes()` und `string.fromUtf8` kommen mit `Bytes` (S7f).

**S7e1, Ergebnis (2026-10-31).** Die Glieder von `string` und `char` in der Prelude über 17
Natives (Format 28): Länge in Bytes, `s[i]` und `s[a..b]` — ein neuer String, `^n` als
Bereichsgrenze, `^n` als Index `LYS-SEM0114` —, `chars()` von beiden Enden, `charIndices()`,
`charCount()`, die Fallabbildungen, die Trims, `s * n`, `string.fromChars`; `Pattern` über String
und `char` mit Lyric 5s `matchAt`/`matchBefore`/`nextIn` und den suchenden, trimmenden,
abstreifenden, ersetzenden und auffüllenden Gliedern, wie Lyric 5 sie darüber schreibt; `c in s`.
Die Natives prüfen Zeichengrenzen mit Lyric 5s Texten („byte i does not begin a character“); die
VM hält die Bytes eines Strings faul, weil Lyric 5 sie nur als Kopie gibt. Statische Glieder an
Skalaren und `string` (`char.fromDigit`, `string.fromChars`) waren `LYS-SEM0052`, jetzt
gerufen. **Gefunden:** (1) `xs * n` mit negativem `n` war `LYS-RT0008`, Lyric 5s ist `LYS-RT0007`
— seit S7b2a, ohne Fall; (2) ein eigenes `class Map` war seit S7d2 `LYS-RES0011`
(„ein eingebauter Typname“) statt die Prelude zu verdecken; (3) ein Syntaxfehler in der Prelude
oder in `std.collections` verschwand still mit seinen Deklarationen — jetzt `LYS-ICE0001` mit Zeile
und Grund (so fiel ein `extend fn(…)`-Block auf, den der Parser nicht nahm); (4) `extend` auf einem
Funktionstyp nahm der Checker hin, ohne dass er wirkte — jetzt abgelehnt mit Uhr S7e2; (5) eine
Kopie setzte eine `else if`-Kette mit einem Frame je Glied ein — die dreißig Varianten von
`UnicodeCategory` sprengten den 2-MiB-Stapel der Unit-Tests (235 rot); `specIfChain` geht sie
iterativ; (6) eine `match` von 400 Armen brachte den Codegenerator, eine `else if`-Kette von 400
Gliedern den Checker zum Absturz (seit S2/S3) — der Codegenerator geht die Kette jetzt in einem
Frame (`ifChain`), und ein Glied einer `else if`-Kette zählt im Parser als Verschachtelungsebene:
über der Grenze `LYS-PAR0045` mit dem Hinweis auf `match`, statt eines Absturzes. Der alte Fall der
Listenwiederholung erwartete RT0008 „wie Lyric 5“ — mit der Regel gezogen. Kosten: der kalte
`hello` ging um etwa 20–35 ms hoch (P21). Spec 12 Regel 8, 02 Regel 1, 03 Regel 16, 05 Regeln 3
und 8, 08; vierzehn Fälle, alle rot gegen S7d4. Mutanten: A 527, B 526, C 527 von 529 — je genau die vorhergesagten Fälle und der veraltete alte Fall (die Unit-Tests dieser Läufe waren am Stand selbst rot, Fund 5); für die Ketten D 528 von 530 und zwei Unit-Tests wie vorhergesagt, E (die Kopie wieder rekursiv) 237 rote Unit-Tests und — anders als vorhergesagt — auch der Fall der 400 Arme: die CLI hält die rekursive Kopie dort ebenfalls nicht.
Fälle 516 → 530.

**S7e2, Ergebnis (2026-10-31).** `split`, `splitN`, `splitOnce`, `matches` und `lines` als
Iteratoren über jedes `Pattern`, neue Strings statt Sichten; `Parse` und `ParseError` (`Empty`,
`Invalid`, `Overflow`, Lyric 5s Texte) für `bool`, `int` — auch `int.parse(s, radix)` — und
`float` (die Form prüft Script nach Lyric 5s `checkFloatText`, den Wert liest ein Native über
Lyric 5s `float.parse`, Format 29); `s.parse<T>()`. Die Ganzzahl nach Lyric 5s Verfahren, die
negative abwärts gezählt, der Überlauf vor jedem Schritt gefragt, weil Scripts `int` beim Überlauf
panikt. Blöcke auf Funktionstypen, Optionals und Tupeln zu festen Typen (Lyric 5 05 §13 Regel 6):
ein Eintrag je Form, `this` die Form, Glieder und Konformitäten; die Defaults einer Konformität
über eine Box, die die Slots der Form trägt, wie bei Skalaren; Kopien für Funktionstypen jetzt
exakt statt geteilt, so wird ein Aufruf über eine Bedingung das Glied des Blocks — damit
`fn(char) -> bool` als `Pattern`. Der Parser nimmt `extend ?T` und `extend (…)` (an dem, was der
Klammer folgt, von einem Aufruf unterschieden). Unbekannte Glieder eines Strings sind
`LYS-SEM0012`, nur `toBytes` (S7f) und die Formen (S7e3) NYI; die `withCapacity`-Panik in Lyric 5s
Worten. **Uhr:** Blöcke über Formen mit Parametern des Blocks (`extend<T> ?T`) → S7e2c, bis dahin
`LYS-NYI0001`. Spec 12 Regeln 8 und 9, 05 Regel 3; acht Fälle, alle rot gegen S7e1; der Fall,
der `extend fn(…)` als NYI verlangte, ging mit seiner Regel. Mutanten: A 535, B 535, C 534 von 537 — je genau die vorhergesagten Fälle.
Fälle 530 → 537.

**S7e2c, Ergebnis (2026-10-31) — damit S7e2 fertig.** Blöcke über eine Form ihrer eigenen Parameter
(Lyric 5 05 §13 Regel 6): `extend<T> ?T`, `extend<A, B> (A, B)`, `extend<A, R> fn(A) -> R` — eine
Vorlage je Art und Stelligkeit, generisch über die Teile wie der Eintrag der Listen über das
Element; der Empfänger bindet die Teile, ein Block zu festen Typen antwortet zuerst; die
Konformitäten bedingt auf die Bedingungen des Blocks, die Defaults über die Box einer Instanz der
Vorlage. Wie bei generischen Typen nennt der Block jeden Parameter einmal in Reihenfolge
(`LYS-SEM0124`), wo Lyric 5 jede Form nimmt (`fn(T) -> T`) — als Abweichung festgehalten. **Gefunden
beim Bauen:** eine Tabelle, schon beim Prüfen eines Aufrufs gebaut, kopierte die Glieder der Vorlage,
bevor deren Rümpfe geprüft waren — leer, und die leere Kopie galt danach überall; die Tabelle kommt
nun erst mit den Kopien (`instantiate`), die Instanz bekommt beim Prüfen nur ihre Konformitäten.
Spec 05 Regel 3 und Abweichungen; zwei Fälle, beide rot gegen S7e2; der NYI-Fall von S7e2 ging mit
seiner Regel. Mutanten: A 536, B 537, C 537 von 538 — je genau die vorhergesagten Fälle.
Fälle 537 → 538.

**S7e3, geschnitten (2026-10-31).** Lyric 5 rendert über `Display` (`show`, `showTo`) und `Debug`
(`debug`, `debugTo`) in einen `StringBuilder`; Script druckt jeden Wert (03 Eq), `{x}` ohne
`Display` in der Debug-Form. **S7e3a** `StringBuilder` (ein Objekt der VM über Lyric 5s Builder),
`Display` und `Debug` in der Prelude, die Skalare und `string` konform; die Debug-Form eines Strings
und eines Zeichens maskiert wie Lyric 5s `escapeTo` (`\"`, `\\`, `\n`, `\r`, `\t`, `\0`,
`\u{…}` für nicht Druckbares) — Script setzte seit S3h nur Anführungszeichen; jeder Wert ist ein
`Debug` (synthetisiert, `x.debug()`, `T :: [Debug]`); ein eigenes `Display` trägt `{x}`, ein eigenes
`Debug` die Debug-Form — die Brücke aus S7d2 (ein `debug()` nur für Typen der Prelude) wird die
Konformität der Collections. **S7e3b** Tupel als `Display` und `Debug` über Blöcke wie Lyric 5s
(Stelligkeit 2–8; `{(1, "a")}` wird `(1, a)`, Ausgaben bestehender Fälle ändern sich), `{x}` eines
Typparameters in einer geteilten Kopie über einen Text-Slot der Tabelle (`Display`, sonst `Debug`),
`StringBuilder.append<T :: [Display]>`.

**Ergebnis S7e3a (2026-10-31).** `StringBuilder` ist ein Objekt der VM über Lyric 5s Builder (sechs
Natives, Format 30); `Display` und `Debug` stehen in der Prelude, die Skalare und `string` sind
`Display`. Ein String und ein Zeichen in einer Debug-Form maskiert ein Native mit Lyric 5s
`debug()` (zwei weitere, `nativeCount` 51). `Debug` gehört zu den synthetisierten Interfaces wie
`Clone` und `Hashable`: `x.debug()` und `x.debugTo(out)` jedes Werts gehen über die Debug-Form, die
ein Typ mit `:: Debug` und eigenem `debug()` selbst schreibt — die Collections listen `Debug` nun,
die Brücke „nur Typen der Prelude“ aus S7d2 ist weg; `T :: [Debug]` nimmt jeden Typ, `x is Debug`
gilt für jeden Wert. `{x}` eines `Display` geht über `show()` — ein Interface-Wert und ein
Typparameter, den `Display` bindet, über die Tabelle. Lyric 5 macht einen Typ mit eigenem `debug()`
ohne Listung zu keinem `Debug`; Script druckt jeden Wert, also bleibt dessen Form synthetisiert
(05 Abweichungen). `debugTo` ist in der Prelude abstrakt: ein Default hätte `this.debug()` über
eine Tabelle gerufen und so jedem Programm den Debug-Slot angelegt (S7c6c2s Lehre) — der Compiler
schreibt es für jeden Wert, über einen Typparameter oder einen `Debug`-Wert ohne ein eigenes
`debugTo` (P30). Gefunden: ein void-Task-Status druckte nicht, sobald irgendetwas über eine Tabelle
druckte (`text of a void`, seit S6a) — der eine Wert von `void` ist nun `()` (Lyric 5 03 M6-5: `void`
steht für das leere Tupel), die Uhr „Text eines void → S7e“ ist eingelöst; ein Zeichenliteral im
Loch eines f-Strings, `'"'`, `'}'`, `':'`, öffnete einen String, schloss das Loch oder begann eine
Format-Spec (seit S2c, Lexer und Leser des Lochs; Lyric 5 liest es); im Slice selbst, über Mutant C:
die synthetisierte Form eines Builders druckte sein Feld, ein Objekt der VM ohne Tabelle
(`LYS-ICE0001`) — seine Debug-Form ist sein Typ, `<StringBuilder>`, wie die einer Task (10 Regel
19). In S7e3b auch: `{x}` eines
`Any`, der ein `Display` hält, über denselben Text-Slot; Listen und Collections als `Display`
(Lyric 5: ihr `show` ist die Debug-Form) für `T :: [Display]`. Kalter `hello`: S7e2 ≈ 263 ms, S7e3a
≈ 280 ms (Median von zehn, dieselbe Maschine und Stunde, laut); die fünf `Display`-Blöcke tragen
≈ 5 ms davon (A/B). Spec 05 Regeln 9 und 21 und Abweichungen, 12 Regel 10 und Abweichungen; neun
Fälle, alle rot gegen S7e2c. Mutanten (elf): A–I, M und N trafen je genau die vorhergesagten Fälle; C verfehlte die Vorhersage (≥4 Fälle der Collections, tatsächlich 13 und einer aus 03, zehn davon Paniken) — und führte zum Fund am Builder.
Fälle 538 → 547.

**Ergebnis S7e3b (2026-10-31) — S7e3 fertig.** Ein Text-Slot neben dem Debug-Slot: je Typ sein
Text — ein `Display` sein `show()` (eine Funktion des Typs, die einer Vorlage generisch wie die der
Debug-Form; ein `show()` eines Blanket-Blocks über `memberCallOn`, dessen Kopie beim Füllen ganz
ist), ein Skalar und ein String ihr eigener aus der Box, jeder andere Wert seine Debug-Form, ein
Funktionswert `<fn>`. `{x}` eines Interface-Werts und eines Typparameters in einer geteilten Kopie
gehen darüber; drinnen in einem anderen Wert bleibt es die Debug-Form. Tupel aus `Display`s sind
eins über sieben Blöcke der Prelude (Stelligkeit 2–8, Lyric 5s; `{(1, "a")}` druckt `(1, a)`, sechs
bestehende Fälle angepasst); Debug-Blöcke für Tupel braucht es nicht, die Debug-Form ist
synthetisiert. Listen sind `Display` ohne Block — Lyric 5s `extend<T :: [Debug]> T[]` druckte über
`T` und legte in jedem Programm den Debug-Slot an (S7c6c2) —: `conformsDirect`, `xs.show()` und
`showTo` neben `debug()`, die Kopie in `memberCallOn`, der Slot in der Tabelle jeder Listeninstanz;
die Tupel bleiben Blöcke, weil ihre Rümpfe über `T :: [Display]` ohne Tabelle laufen. Map, Set und
Deque sind `:: [Debug, Display]`, `show()` ihre Debug-Form; `StringBuilder.append<T :: [Display]>`.
Gefunden: ein String in einem Interface-Wert druckte allein in Anführungszeichen — gegen 05 Regel 9,
und ein Fall und ein Unit-Test pinnten die falsche Form (seit S3i); `{x}` einer Instanz einer
generischen Klasse mit eigenem `Display` druckte leer, und danach auch ihr direkter `show()`-Aufruf
(S7e3a selbst, an dessen Build geprüft; ein Tupel ebenso): `shownBy` rief beim Prüfen
`memberCallOn`, das für die Kopien gebaut ist — belegt ist der Ort (Bisektion über vier Builds),
nicht, warum die Kopie leer ausfiel. `shownBy` ruft ein eigenes `show()` jetzt über eine Funktion
des Typs, wie die Debug-Form erreicht wird, ein Tupel und einen Blanket-Block wie geschrieben
(`showCall`). Ein erster Mutant dazu überlebte: er drehte den Zweig der Vorlagen zurück, den eine
konkrete Instanz nicht nimmt; der zweite (T2) traf den richtigen und tötete auch die Fälle der
Collections, die nun generische `Display`-Klassen sind. Kalter `hello`, zwanzig Runden im
Wechsel: S7e3a ≈ 283 ms, S7e3b ≈ 300 ms; die Tupel-Blöcke tragen ≈ 13 ms davon (A/B im Wechsel — eine Messung in Zehnerblöcken hatte sie unter
der Drift der Maschine verdeckt), P21. Spec 05 Regeln 9 und 21, eine Abweichung weniger, 12 Regel
10; drei Fälle neu, einer verstärkt, sechs angepasst — alle zehn rot gegen S7e3a. Mutanten (elf): P, Q, S, V, W und Z trafen je genau die vorhergesagten Fälle; R, U und X trafen mehr (R auch den eigenen `show` über `showFnOf`, U zwölf statt sechs Fälle — Tupel aus Zahlen ebenso —, X zwei bestehende Fälle, die Listen über `Display` erreichen); T überlebte, T2 tötete (oben).
Fälle 547 → 550.

**S7e4, geschnitten (2026-10-31).** Lyric 5 12 §2 gibt die Formatsprache (`[[fill]align][sign][#][0]
[width][grouping][.precision][type]`, was auf welchen Typ passt, `LYR-SEM0164`, die Rundung „half away
from zero“ auf den exakten Binärziffern) und `std.fmt.format(template, args: Display...)`, das sie
zur Laufzeit liest; 08 §1 Regel 1 die variadischen Parameter, die `format` braucht. Scripts Parser
lehnt `xs: int...` und `xs...` mit `LYS-PAR0008` ab, ohne NYI und ohne Uhr; eine Format-Spec im Loch
ist NYI mit der Uhr S7e. **S7e4a** variadische Parameter: `xs: T...` zuletzt, ohne Default, nicht
benannt, die übrigen Positionsargumente als `T[]` — ein Array darin ein Element, wo `T` es nimmt
(`Any...`, `T...`) —, `xs...` breitet ein Array über den Parameter (`LYS-SEM0166` sonst), ohne Kopie;
ein variadischer Funktionswert und eine Methode ebenso. **S7e4b** die Formatsprache in f-Strings:
die Spec beim Übersetzen gelesen und geprüft (`LYS-SEM0164`), die Skalare über Natives auf Lyric 5s
`format(spec, out)` — dieselbe Ausgabe, dieselbe Rundung —, ein `Display`-Typ und `?` über die
Polsterung des Texts (Lyric 5s `string` als Format), `interface Format` für eigene Formate, die
Spec wie geschrieben. **S7e4c** `std.fmt.format` in Script über dieselben Natives, `{}`, `{i}`,
`{{`, Panik `LYS-RT0008` für alles, was der Compiler im f-String ablehnt.

**Ergebnis S7e4a (2026-10-31).** Der Parser liest `xs: T...` als `T[]` mit einer Marke und `xs...`
als Ausbreitung, wie Lyric 5s Parser. `callAmong` nimmt zuerst einen Kandidaten genau der Zahl,
dann einen variadischen; `gatherRest` macht aus den übrigen Positionsargumenten ein Array-Literal,
dem variadischen Parameter beim Namen gegeben — so prüft und bindet es wie jedes Literal
(`count<T>(xs: T...)` mit `count([1, 2])` ist `T = int[]`, gegen Lyric 5 geprüft); eine Ausbreitung
ist das Array selbst. `LYS-SEM0024` (zuletzt, ohne Default), `LYS-SEM0166` (eine Ausbreitung, am
variadischen Parameter, allein im Rest — auch wo ein Aufruf `callAmong` nie erreicht, `println(xs...)`),
`LYS-SEM0119` für den benannten variadischen Parameter, `LYS-PAR0060` für eine lokale Funktion mit
Lyric 5s Wortlaut. Eine abgelehnte Ausbreitung wird wie in Lyric 5 als nichts geprüft, ihr Parameter
nicht zusätzlich fehlend genannt — ein Unit-Test, weil ein Konformanzfall nur Vorhandenes prüft. Ein
Funktionswert einer variadischen Funktion ist `fn(T[]) -> R`, mit dem Array gerufen (Lyric 5
ebenso). Spec 08 Regel 6; drei Fälle, alle rot gegen S7e3b. Mutanten (acht): jeder traf genau die vorhergesagten Fälle und Tests — auch H, der allein am Unit-Test hängt.
Fälle 550 → 553, Tests 357 → 358.

**Ergebnis S7e4b (2026-10-31).** Ein Modul `vm/fmt.lyr` liest eine Spec wie std.cores `readSpec` und
sagt mit dessen Worten, was an ihr für welche Art Wert nicht passt — einmal für zwei Nutzer: der
Checker lehnt eine Spec im f-String ab (`LYS-SEM0164`), und das Native `fmt.problem` lässt die
Prelude eine zur Laufzeit gelesene als Script-Panik ablehnen (`LYS-RT0008`), bevor Lyric 5s
Formatierung sie sieht — deren eigene Panik beendete sonst den Prozess. Geschrieben wird mit Lyric 5s
öffentlichen `fstringFormatted` und `fstringPadded` (vier Natives `fmt.int`, `fmt.float`, `fmt.str`,
`fmt.pad`, Format 31): dieselben Vorgaben und dieselbe Rundung („half away from zero“ auf den
exakten Binärziffern, `{2.675:.2f}` ist `2.67`); ein `char`, ein `bool` und jeder andere Wert werden
auf ihrem Text gepolstert, `?` auf der Debug-Form. `interface Format { fn format(spec: string, out:
StringBuilder) }` mit den Skalaren und `string` als Konformern; ein eigener Typ liest die Spec wie
geschrieben, über eine generische Hilfe der Prelude. Ein Native braucht in der Prelude einen
getypten Mantel (`__fmtProblem`), sonst `LYS-ICE0001`. Der Pin `whatLyricScriptHasNot` (die
Format-Spec als NYI) ging mit seiner Uhr; er nimmt jetzt `toBytes()` (S7f). Kalter `hello`, zwanzig
Runden im Wechsel: S7e4a ≈ 313 ms, S7e4b ≈ 328 ms; die fünf `Format`-Konformitäten ≈ 8 ms davon (A/B
im Wechsel), P21. Spec 12 Regel 11 und Abweichungen; fünf Fälle, alle rot gegen S7e4a. Mutanten (acht): jeder traf genau die vorhergesagten Fälle.
Fälle 553 → 558.

**Ergebnis S7e4c (2026-10-31) — S7e fertig.** `std.fmt` ist ein Modul in Script (`std/fmt.lyrs`, ohne
Recht): `format(template, args: Display...)` liest die Vorlage beim Lauf wie Lyric 5s `std.fmt`, mit
dessen Paniktexten (`LYS-RT0008`); ein `Format` liest seine Spec selbst — die Skalare über die Natives
aus S7e4b, geprüft vor Lyric 5 —, jeder andere Wert wird auf seinem Text gepolstert, `?` auf der
Debug-Form, die in Script jeder Wert hat. Gefunden: das Modul las die Zeichen über
`chars().toArray()`, einen Adapter aus `std.iter`, den der Lader im CLI nachzieht, weil der Text
`.toArray` nennt — allein übersetzt (der Unit-Test jedes Moduls) war es ein Fehler; es sammelt die
Zeichen jetzt selbst. Spec 12 Regeln 2 und 12; fünf Fälle, alle rot gegen S7e4b. Mutanten (acht): jeder traf genau die vorhergesagten Fälle.
Fälle 558 → 563.

**Ergebnis S7e4d (2026-10-31) — die Uhren, die S7e hinterließ.** Mit S7e fertig zeigten noch Uhren
auf S7e: `laterClock` gab jedem Typ außer den Zahlen „S7e“ — ein unbekanntes Glied an `bool`, `char`,
einem Tupel, einem Optional und einem Funktionswert war `LYS-NYI0001` statt `LYS-SEM0012`, und
`[null]` druckte nicht („text of a null“). Jetzt `LYS-SEM0012`, und `null` druckt `null`; die Zahlen
behalten ihre Uhr (S7f). Die Zweige über `Ty.Map` mit der Uhr S7d sind fort — `Ty.Map` entsteht
seit S7d2 nicht mehr, die Maps sind Klassen —, ebenso `laterClock` und der Leise-Modus der
Debug-Form (`quietDebug`): was der Rest-Zweig noch erreicht, `never` und eine Zelle, hält keinen
Wert, den ein Programm druckt. Gefunden beim Abschluss von S7e, mit `grep` nach den Uhren im Code.
Ein Fall neu, einer verstärkt, beide rot gegen S7e4c. Mutanten (zwei): beide trafen genau den vorhergesagten Fall.
Fälle 563 → 564.

**S7f, geschnitten (2026-10-31).** Lyric 5 12 §Numbers gibt den Turm `Num`, `Signed`, `Integer`,
`Float` (P25), die Glieder von `Integer` (`checked…`, `saturating…`, `wrapping…`, `pow`, Bitzählungen,
Rotationen) und von `Float` (Statics, `isNan` …, `totalCompare`, `toBits`/`fromBits`), `clamp` an
`Ordered` und `std.math`. Script hat eine Ganzzahl und eine Gleitkommazahl (03 K3): Lyric 5s
Verengungen (`int8.exact`, `clamping`) haben kein Ziel. `static let` in einem Interface und `T.zero`
über eine Einschränkung gehen schon; eine Konstante am Namen eines Skalars, `int.max`, ist heute
`LYS-SEM0052`. **S7f1** der Turm in der Prelude mit seinen Gliedern, Konstanten am Skalarnamen,
`+% -% *%` (03 Überlauf), `clamp`, `sum`/`product` über `Num` statt über `int` und `float` (P25).
**S7f2** `std.math` — die Funktionen über Natives auf Lyric 5s `math` (dieselben Bits auf jeder
Plattform), `abs`/`signum` über `Signed`, `min`/`max`, `gcd`/`lcm`, `lerp`, `pi`/`e`/`tau`.
**S7f3** `From`/`Into` mit 05 §13 Regel 9 (P19) und P22. **S7f4** `BigInt` in der VM, Literale über
`FromIntLiteral`, die Kostenregeln. **S7f5** `Bytes`, `b"…"`, `toBytes()`, `string.fromUtf8`.
**S7f6** `std.random`, geseedet ohne Recht, ungeseedet mit `os` (01 S8).

**S7f1, neu geschnitten, und Ergebnis S7f1a (2026-10-31).** Der Turm braucht, was Lyric 5 05 §8
Regel 7 sagt und Scripts Spec über die Basis zusagt, gebaut war es nie: eine Elternliste ist eine
Einschränkung auf `Self`. Ein Elternteil `Add<Out = Self>` — oder `Add`, dessen `Rhs` `Self`
vorgibt — wurde gelesen, wo `Self` kein Typ war: `Add<?>`; durch `T :: [Ring]` war `T` kein
`Add<T>`, und `float` mit seinen zwei `add` meldete `LYS-SEM0085` (seit S7c5c1, mit den
Operator-Interfaces). **S7f1a** behält einen Elternteil über `Self` geschrieben am Interface
(`Synthesized.selfParents`) und liest ihn, wo `Self` bekannt ist: an der Einschränkung eines
Typparameters samt seinen Fixierungen — `a + b` ist ein `T`, unfixiert ein `T.Out`, wie Lyric 5,
gegen den Compiler geprüft —; am eigenen `Self` der Rümpfe des Interfaces (`selfFirst`); an einem
Typ, der das Interface listet — dort kommt ein Elternteil mit, wo der Typ ihm nicht schon
konformiert, seine Glieder aus derselben Liste, und der Typ antwortet wie fixiert
(`LYS-SEM0042`). **S7f1b** der Turm, **S7f1c** `clamp`, `sum`/`product` über `Num`. Spec 05
Regel 22; zwei Fälle, beide rot gegen S7e4d. Mutanten (sechs): A, B, C, E und F trafen je genau die vorhergesagten Fälle; D (der Typ nimmt keinen Elternteil mit) traf auch den Lauffall — die Kopie ruft `add` nicht beim Namen, wie vorhergesagt, sondern über die Konformanz.
Fälle 564 → 566.

**Ergebnis S7f1b (2026-10-31).** Der Turm steht in der Prelude: `Num` mit `zero`, `one`,
`isZero()` und den Operatoren `<Out = Self>` als Eltern (S7f1a trägt sie), `Signed`, `Integer`
(`min`, `max`, `bitWidth`, `isSigned`, `checked…`, `saturating…`, `wrapping…`, `pow`, Bitzählungen,
Rotationen), `Float` (`epsilon`, `infinity`, `nan`, `min`, `max`, `leastPositive`, `fromBits`, `isNan`
…, `toBits`); `int` und `float` konform. Die Glieder schreibt `int` selbst, über `+%`, `-%`, `*%` in
Script; Bitzählungen und Rotation über Natives auf Lyric 5s eigene `Integer`-Glieder, die Bits einer
Gleitkommazahl über zwei Natives, die nichts tun — die VM hält sie als Bits (Format 32). Eine
Konstante steht am Namen eines Skalars, `int.max` (`LYS-SEM0052` bis hier). Gefunden: der Durchgang,
der „nur Einschränkung“ von den Eltern erbt, las jede Deklaration im Modul der letzten — das `Num`
der Prelude machte ein eigenes `Num` eines Skripts zur bloßen Einschränkung (seit S7c4a, dessen
Korrektur nur den ersten Durchgang traf). Zwei Fälle — einer aus S7f1a — und ein Unit-Test gaben
`int` ein eigenes `zero`: jetzt das der Prelude (Lyric 5 lehnt das zweite ebenso ab), der Block leer. In der Prelude kostete der Turm einen kalten `hello` rund 74 ms (Median 367 → 441 ms, dreißig Runden im Wechsel) statt der vorhergesagten 15–30. Kein einzelner Schuldiger: Phasenzeiten zeigen 100 Funktionen und 37 Slots mehr, `declare` doppelt so lang; das Merken in `selfFirst` brachte nichts. Allein das Parsen der Prelude nimmt rund 140 von 430 ms. Also dasselbe wie bei `std.iter` (S7c6b1) und den Collections: `std/numbers.lyrs`, vom Lader dazugemischt, wo ein Modul einen Namen des Turms nennt, seine Namen die der Prelude — `hello` wieder gleichauf mit S7f1a (519 gegen 520 ms); ein Unit-Test pinnt die Erkennung in beide Richtungen.
Spec 12 Regel 13 und Abweichungen; fünf Fälle neu, zwei angepasst, alle sieben rot gegen S7f1a.
Mutanten (neun): B, C, D, F, G, H und J trafen je genau die vorhergesagten Fälle; I traf die Fälle, die den Turm nennen, bis auf `a_scalar_names_only_its_constants`, das auch ohne Turm `LYS-SEM0012` ist; A verfehlte die Vorhersage — die Prelude las `int.min` damals selbst, ohne die Konstante übersetzte nichts.
Fälle 566 → 571, Tests 358 → 359.

**Ergebnis S7f1c (2026-11-05) — S7f1 fertig.** `clamp` ist eine Vorgabe von `Ordered` in der
Prelude. `sum` und `product` stehen auf `Num`, in `std/numbers.lyrs`, nicht in `std.iter`: ein
Programm mit einem Adapter zahlt so den Turm nicht mit, und die Erkennung liest `std.iter`s eigenen
Text nicht mehr; `average` bleibt in `std.iter`, Scripts Zugabe über `int` und `float`. Gefunden: eine
Vorgabe, die generisch über `Self` ist, bekam an einem Skalar den Empfänger in einer Box — der
Zweig für benannte Typen hatte den Fall „der Empfänger, wie er ist“, der für Skalare nicht. Mit zwei
`Self`-Parametern war das fehlerhafter Bytecode (`LYS-ICE0002`), mit einem las die Kopie falsche
Register, still (seit S7c1b); `5.clamp(1, 3)` panikte. Spec 12 Regeln 4 und 13, eine Abweichung
weniger; vier Fälle, alle rot gegen S7f1b. Mutanten (sechs): jeder traf genau den vorhergesagten Fall.
Fälle 571 → 575.

**Ergebnis S7f2 (2026-11-05).** `std.math` ist ein Modul in Script: `min`/`max`, `gcd`/`lcm`, `lerp`,
`abs`/`signum` über den Turm wie in Lyric 5 geschrieben, die Elementarfunktionen über zwei Natives
(`math.one`, `math.two`, Format 33) auf Lyric 5s `std.math`: die Ausgabe zweier Programme ist
bytegleich mit dem, was Lyric 5 selbst druckt, und daraus stammen die Sollwerte der Fälle. Geplant
war `float` statt `T :: [Float]`, weil Script nur einen Float hat; das wäre eine Abweichung gewesen,
und ein generisches Programm wäre abgelehnt worden. `T.fromBits(native(x.toBits()))` hält sie auf,
kostet aber das Dreifache des Aufrufs (14,0 µs gegen 4,4 µs, Debug, abwechselnd gemessen). Der Native
nimmt die Bits darum direkt aus dem Register, der Aufruf kostet so viel wie der über `float`; ein
eigener `Float` eines Programms erreicht, was über den Turm geschrieben ist, und ist an einer
Elementarfunktion `LYS-SEM0028`, dort, wo die Kopie entsteht.

**Gefunden, weil die Messung ein Release-Binary brauchte: es lief nicht.** Die CI und jeder Lauf
hier bauen Debug. (a) Seit S7e1 endete das Release-Binary schon bei `println("hi")` mit `LYR-RT0006`:
Lyric 5 prüft beim Eintritt das Doppelte aller IR-Slots einer Funktion, bei `runTask` 265 KB gegen die
256 KiB eines Tasks in Release, bei einem realen Frame von rund 4 KB. Die Natives stehen jetzt in
`callNative` (`runTask` fragt noch 217 KB, das bleibt knapp); lyric#668. (b) Unter `-O2` zerlegt SROA
einen Zeiger im Keller, wo eine Enum-Variante am selben Offset ein Byte hat; der konservative Scan
liest ausgerichtete Worte und sieht ihn nicht, die Zeile gilt als frei, und `memset` trifft das
lebende Objekt. Belegt an `parseIf` mit Hardware-Watchpoint und Keller-Dump: Release 543/582, Debug
582/582; `opt = 1` ist schlechter, Boehm auch kaputt, nachbauen ließ es sich klein nicht; lyric#667.
Das ist in Lyric 5 zu beheben, Script läuft bis dahin auf Debug (P31). Spec 12 Regeln 2 und 14; sieben
Fälle, alle rot gegen S7f1c. Mutanten (acht): sieben wie vorhergesagt; der achte, `lerp` naiv am fernen Ende, überlebte, weil `lerp(0.1, 0.3, 1.0)` auch naiv exakt ist: der Fall prüfte die Grenze nicht und nimmt jetzt `lerp(0.7, 0.1, 1.0)`, naiv 0.09999999999999998; danach getroffen.
Fälle 575 → 582.

**Ergebnis S7f3 (2026-11-06).** `From<T>` und `Into<T>` stehen in der Prelude, `Into` als Block
`extend<T, U :: [From<T>]> T :: [Into<U>]`: `U` nennt nur die Konformanz (05 §13 Regel 9, Spec 05
Regel 23). So ein offener Block fragt zur Übersetzung erst, wo eine Instanz verlangt wird, und ein
Block, der ohne Annahme reicht, geht ihm vor (`blanketPick` in zwei Stufen; zwei offene sind
SEM0121). Was keine Stelle fragt, aber `is` zur Laufzeit sucht, gibt `conformOpen` vorab durch
Aufzählen der Typen, die `From` an sich tragen. P22 mit: ein Block auf einer Instanz hält mehrere
Glieder eines Namens (`anotherOnInstance`, `setOf`), und ein abgelehntes Glied wählt nichts mehr.
Dazu `util.f<int>(x)` durch den Modulnamen und der Positionstyp an einem Modulaufruf.
Stiller Fehlschlag unterwegs: `fn twice2<U :: [From<Meters>]>(m) = m.into()` druckte 2 statt 3, weil
ein geteilter Aufrufer `Any` an die exakte Kopie von `into` gab. Jede Instanz eines generischen
Interfaces ist jetzt exakt, festgehalten von `a_conversion_handed_on_by_a_generic`.
Drei Fehler in Lyric 5, wo Script der Spec folgt: lyric#670 (ein Wert `Into<X>` → ICE), lyric#671
(ein Block auf einer Instanz hält keine zwei Glieder zweier Instanzen), lyric#672 (die Beschränkung
einer generischen Methode, die den Parameter des Typs nennt). Spec 05 Regeln 12, 18, 23; 12 Regel 15.
Rot-Lauf: 15 von 19 rot gegen S7f2; zwei Vorhersagen falsch, weil der Runner überzählige Codes nicht
bemängelt. Mutanten (15): 13 treffen wie vorhergesagt oder mehr, zwei Lücken. Der Mutant „eigenes
`into` antwortet in der Kopie" ließ den dafür geschriebenen Fall grün: ein Struct läuft über die
Tabelle, nur eine Kopie am Skalar erreicht den direkten Aufruf; neuer Fall
`a_values_own_into_at_another_instance`, an Lyric 5 geprüft. Der Mutant „ein abgelehntes Glied wählt
mit" überlebte, weil überzählige Codes nicht zählen; neuer Test `aRefusedMemberChoosesNothing`.
Fälle 582 → 602, Tests 359 → 360.

**Ergebnis S7f4 (2026-11-06).** `BigInt` steht in `std.math`: ein `Signed`, `TotalOrder`, `Hashable`,
`Clone`, `From<int>`, `FromIntLiteral`, `Shl`, `Shr`, kein `Integer`, denn das ist eine feste Breite.
Die Zahl selbst ist `src/vm/bigint.lyr` in Lyric 5, 32-Bit-Wörter mit Vorzeichen, Division nach
Knuth D; 17 neue Natives (`big.*`, 62–78), Format 34. Die Kostenregeln (01 S5c) gelten erstmals für
ein Native: `charge` nimmt die Kosten aus den Operanden **vor** der Arbeit, und reicht das Budget
nicht, hält `.CallN` die Instanz an dieser Stelle an, ohne dass gerechnet wurde. Spec 12 Regel 16
nennt die Formeln, `theNativesOfABigIntChargeByTheirOperands` prüft jede genau: mit der Summe läuft
es durch, mit einer Einheit weniger hält es an. Die Grenze von 2^31 Bits fragt Shift und Produkt vor
dem Anlegen (`LYS-RT0002`). `x + 1` bleibt `LYS-SEM0003` (ein Operand ist keine Stelle mit Zieltyp,
03 Lit) und ein Literal jenseits von `int` `LYS-PAR0007`: P32.
Zwei Fehler im Compiler dabei gefunden, beide von `std.math` selbst ausgelöst. Ein Struct mit eigenem
`equals` und einem `Any`-Feld war `LYS-SEM0059`, gegen die Spec und gegen Lyric 5: `notEquatable`
fragt das eigene `equals` jetzt vor den Feldern. Und **still falsch**: der Wert eines `static let`
wurde im Namensraum des Importeurs geprüft, der das Skript ausführt; `fn helper(): int = 99` im
Importeur machte aus `P.one.v` 99 statt 1. `staticInitStmts` prüft ihn jetzt im Modul, das ihn
erklärt; `a_types_constant_reads_its_modules_names` hält es fest. Gefunden, weil ein nacktes
`import std.math` plötzlich SEM0002 auf `BigInt` meldete, in `everyModuleOfTheStandardLibraryCompiles`.
Kein älteres schweres Native bucht seine Kosten (`sort`, `repeat`, `replace`, `split`): P33.
Rot-Lauf: 20 von 21 rot gegen S7f3, grün nur `a_big_int_literal_is_an_ints`, wie vorhergesagt.
Mutanten (21): alle getötet. Mutant Q und R treffen mehr als vorhergesagt, auch die älteren
`std.math`-Fälle, weil das Modul jetzt `BigInt` lädt. Kaltstart von `import std.math`: 582 → 623 ms;
wer es nicht nennt, zahlt nichts.
Fälle 602 → 623, Tests 360 → 362.

**Ergebnis S7f5 (2026-11-06).** `std/bytes.lyrs`, geladen, wo ein Modul `Bytes`, `fromUtf8`, `Utf8Error`
oder ein `b"…"` nennt; ein String, der auf `b` endet, nennt nichts. Hinter der Klasse 17 Natives über
`ScriptBytes`, die wie `BigInt` vor der Arbeit buchen: `1 + n / 32`, eine Scheibe, was sie kopiert. Ein
`b"…"` wird eine Textkonstante mit einem Zeichen je Byte (Latin-1) und bei jeder Auswertung neu.
`string.fromUtf8` wirft `Utf8Error` mit dem Offset, `fromUtf8Lossy` ersetzt. Eine Schleife über eine
Million Bytes braucht im Debug-Bau rund das 1,45-fache einer Liste (17–18 s gegen 12 s). Zwei Dinge
stehen noch aus und kommen mit S7g: `fs.readBytes`, `fs.writeBytes`.
Gefunden: `{b:?}` war `LYS-ICE0001`, weil `Bytes` `Debug` nicht sagte, und damit das Allgemeine dahinter:
`{x.v:?}` auf einem `BigInt` erreichte aus einem Skript den ICE, denn das Feld ist lesbar. Jetzt
`LYS-RT0007` („an object of the VM has no members“), zwei Fälle, ein Satz in Regel 17.
Der Fall `string_members_to_come` verlangte `NYI0001` für `toBytes` und fiel erst im Prüflauf auf: auf
`SEM0012` gekürzt, `a_member_no_string_has`.
Rot-Lauf: 30 von 33 rot gegen S7f4, grün die zwei des Lexers und der Fall zu `^n` auf fremdem Typ, wie
vorhergesagt. Mutanten (29): alle getötet. **Drei davon erst im Nachlauf:** `mutS7f5A.py` und
`mutS7f5a.py` sind unter Windows eine Datei, im ersten Lauf waren die Zeilen A, B, C in Wahrheit `a`,
`b`, `c`; auffällig, weil ihre Treffer nicht zur Vorhersage passten. Kaltstart (Median aus 20): `println(1)`
315 → 328 ms, also auch wer `Bytes` nicht nennt, zahlt etwas, in dieser Streuung (302–485) nicht sicher
von null zu trennen; mit `b"a"` 380 ms.
Fälle 623 → 656, Tests 362 → 364.

**Ergebnis S7f6 (2026-11-06).** `std.random` hält `class Random` über Lyric 5s Generator: `Random.seeded(n)`
gibt **denselben Strom** wie Lyric 5, der Fall `random_is_lyric_5s_stream` vergleicht gegen die Ausgabe
desselben Programms dort, auch wie viele Züge jede Operation nimmt. Das Modul fragt nach keinem Recht.
Was aus dem System zieht, steht in **`std.random.system`**, Recht `os`: `fresh()` und die freien
`nextInRange`, `nextFloat`, `shuffle` über den einen Generator des Programms. Lyric 5 hat beides in einem
Modul, Rechte hängen hier aber am Modul (P35). `nextBytes`, `shuffle`, `choice`, `sample` sind Script.
Gefunden, und im Prüflauf nicht sichtbar: **`import std.random` kostete +204 ms kalt**, weit über der
Vorhersage. `namesNumbers` prüfte Teilstrings, `nextFloat` enthält `Float`, jeder Nutzer lud den Turm;
auch ein eigenes `nextFloat` im Skript hätte das getan. `holdsName` prüft jetzt ganze Namen: rund +80 ms
(`println(1)` 300 ms, mit `import std.random` 380 ms; `Bytes` bleibt, wegen `nextBytes`). `println(1)` selbst
4,5 ms teurer, in der Streuung. `everyModuleOfTheStandardLibraryCompiles` geht jetzt durch den Loader: es
kannte nur den Turm als Abhängigkeit.
Rot-Lauf: 10 von 10 rot gegen S7f5. Mutanten (22): 21 getötet. **SH überlebte zuerst:** `k` über der Länge
panikt auch ungeprüft mit `RT0008`, im nächsten Zug; der Fall prüft jetzt den Text. **SU überlebt** (ein
geseedetes `own` in `std.random.system`): dazu müsste ein Fall zwei Läufe vergleichen, und das kann der
Runner nicht; mit `std.process` (S7h) lässt es sich nachholen, dort als Fall vorgemerkt.
Fälle 656 → 666, Tests 364.

**S7f fertig.** `int`/`float`-Turm, `std.math`, `From`/`Into`, `BigInt`, `Bytes`, `std.random`.

**S7g, neu geschnitten (2026-11-06).** Zu groß für einen Schritt; der Reihe nach, jeder mit Spec, Fällen,
Rot-Lauf und Mutanten:
- **S7g1** `std.io` über Speicher, ganz in Script: `IoError`, `IoErrorKind` (in die Prelude, weil `readLine`
  sie wirft), `Reader`/`Writer`/`Seek` als Interfaces mit Vorgabe-Methoden statt `extend<R>`, `copy`,
  `ByteReader`, `ByteBuffer`, `BufReader`, `BufWriter`, `TextReader`, `TextWriter`. Go-Form über `Bytes`:
  `read(into)` füllt von vorn, einen Slice-Typ gibt es nicht. Ein Native `bytes.copy`, das nach Bytes bucht.
- **S7g2** Die Konsole: `stdin()`, `stdout()`, `stderr()`, `flush()`, `eprint`; `readLine()` wirft `IoError` statt
  `null` zu geben. Der allgemeine Weg, auf dem ein Native wartet, entsteht hier mit seinem ersten Nutzer.
- **S7g3** `std.path` in Script, keine Natives außer dem Trenner; ohne Recht.
- **S7g4** Auf dem Weg aus S7g2 `std.fs`: `File`, die Bequemen (`readText`, `readBytes`, `writeText`,
  `writeBytes`, `appendText`, `lines`).
- **S7g5** `std.fs`, Verzeichnisse: `metadata`, `createDir`, `remove`, `rename`, `readDir`, `canonicalize`,
  `absolute`, `createDirAll`, `removeAll`, `copy`, `walk`, `tempDir`, `tempFile`.
- **S7g6** `fs.glob` in Script (12 Um).

**Ergebnis S7g1 (2026-11-07).** `std/io.lyrs`, 400 Zeilen Script: `Reader`, `Writer`, `Seek`, `copy`,
`ByteReader`, `ByteBuffer`, `BufReader`, `BufWriter`, `TextReader`, `TextWriter`. `IoError` und `IoErrorKind`
stehen in der Prelude, `import std.io { IoError }` nennt, was jedes Modul sieht. Zwei Natives: `bytes.copy`,
nach Bytes gebucht und richtig bei Überlappung, und `bytes.find`, damit eine Zeile nicht Byte für Byte im
Interpreter gesucht wird. Format 37. Abweichungen von Lyric 5, alle aus der Go-Form über `Bytes`: `read(into)`
füllt von vorn, weil es keinen Slice-Typ gibt; `ByteBuffer.toBytes()` statt `toArray`; `readToEnd` gibt `Bytes`;
Vorgabe-Methoden auf dem Interface statt `extend<R>`. `@NonExhaustive` gibt es in Script nicht: ein `match` über
`IoErrorKind` wird nicht zum `_` gezwungen, die Spec sagt es nur (P36). Ein qualifiziertes `io.IoError` geht nicht;
die Warnung für einen nie geschlossenen `BufWriter` kommt mit den Lints (S11).
**Gefunden beim Messen, derselbe Fehler wie in S7f6:** `import std.io` kostete kalt über 600 ms unter Last, die
Vorhersage war +40..80. Der Sprung lag an einem Feld: `this.taken` enthält `.take`, `namesIter` prüfte
Teilstrings und lud `std.iter`. Beide übrigen Prüfungen gehen jetzt über `holdsName`. Danach, CPU-Minimum:
`let b = b"a"` 511 ms, `import std.io` 619 ms, also +108; `println(1)` 428 → 474 im Minimum, im Median 562 → 522:
Die Last einer parallelen Sitzung überdeckt, was die Prelude kostet. Das wird am Ende von S7g bei Ruhe nachgemessen.
Wanduhr unter Last taugt nicht: `println(1)` allein streute dabei zwischen 352 und 576 ms.
Rot-Lauf: 26 von 26 rot gegen S7f6. Mutanten (39): alle getötet außer IV (Kontrolle ohne Wirkung) und **IS**: ein
Byte unter `0xC0` mit Größe 1 statt 0 ändert nichts, weil `fromUtf8` es genauso ablehnt. Der Zweig war tot und ist
weg. Dass ein Byte ab `0xF8` nicht auf drei weitere wartet, prüft kein Fall: `ByteReader` wartet nie, sichtbar wäre
es erst an einer Konsole. Fälle 666 → 692, Tests 364.

**Ergebnis S7g2 (2026-11-07).** `stdin()`, `stdout()`, `stderr()`, `flush()`, `eprint`; `eprintln` und `readLine`
sind Prelude und zugleich aus `std.io` importierbar, auch unter anderem Namen. `readLine` wirft jetzt
`[IoError, Cancelled]`. **Der allgemeine Weg:** `Op.CallW` ersetzt `Op.ReadLine` an derselben Stelle (Format 38);
`nativeWaits` sagt, welches Native wartet, der Verifier lehnt ein Native am falschen Op ab. Gebucht wird vor dem
Start, das Native läuft in einer Lyric-5-Task, die Antwort landet wie ein Rückgabewert. Ein Fehler kommt als Zahl
`-(art << 32 | code)` zurück und wird in Script zum `IoError` (`__ioFailure`), ein Text über ein Halter-Argument:
So baut die VM kein Script-Objekt, Vorbild sind die Task-Zustände. Gelesen wird in ein eigenes Feld und erst bei der
Ablieferung kopiert, gekürzt auf das, was die `Bytes` dann noch sind (Fall `bytes_cut_while_a_read_waits`). Ausgabe
wartet nicht: Wie `print` hält eine volle Pipe die Instanz auf, gebucht nach Bytes.
**Echter Fehler, gefunden durch die neue Richtlinie `merge-streams`:** Der Bericht eines Panics oder Fehlers stand
vor der noch gepufferten Ausgabe. `finish` leert jetzt zuerst.
Abweichung von Lyric 5: Dort bricht `cancel` die Konsole nicht ab, hier schon (10 Regel 18), daher `Cancelled`.
Von Hand, ohne Fall: `stdout().flush()` in `| head -1` gibt `broken pipe (written to the standard output)`; ein
bloßes `println` dort endet mit Status 141, kein Weiterlaufen.
Runner: `stdin-hex`, `merge-streams`, `stdout-gone`, `stdin-refuses`; ein Lauf liest Bytes statt Text.
Kaltstart in Ruhe, `println(1)`, 20 Runden, CPU: 303 → 311 ms im Minimum, 308 → 320 im Median, also etwa +10.
Das ist die Prelude mit `__ioFailure`. Die Sorge aus S7g1 war Last, nicht Kosten.
Rot-Lauf: 23 von 27 rot gegen S7g1; grün bleiben, was zu Recht schon stimmte (zwei Ablehnungen ohne den Namen,
`readLine` ohne Fehler, beide Zeilenenden). Mutanten (36): alle getötet außer drei. **KP:** ein leeres `into` vorab
abzufangen ändert nichts, der Zweig ist weg, Fall `stdin_read_into_nothing_takes_nothing`. **KQ:** eine Eingabe, die
der Lauf verweigert, konnte der Runner nicht herstellen; jetzt `stdin-refuses`, Fall
`an_input_that_refuses_throws`. **LE:** `fn eprintln` warnte vor dem Verdecken in keinem Test; jetzt Unit-Zeile.
Fälle 692 → 721, Tests 366.

**Ergebnis S7g3 (2026-11-07).** `std/path.lyrs`, 260 Zeilen Script, ein Native für den Trenner, kein Recht (Format 39).
Lyric 5 rechnet auf Bytes über `Slice<uint8>`; hier liest `scan` den Pfad mit `/` an jeder Stelle, jeder Offset bleibt
gültig. **Differential gegen Lyric 5:** dieselben rund 80 Pfade durch jede Funktion, 31 × 31 Paare durch `relative`,
1956 Zeilen, 0 Unterschiede. Die Windows-Formen laufen dabei auf Linux, mit eingesetztem Trenner auf beiden Seiten;
der Kontrolllauf gegen ein veraltetes Binary gab 1538 Unterschiede, die Probe sieht also etwas. Dieselbe Technik
trägt die Mutanten: `std.path` als Nutzermodul neben dem Fall, je Mutant beide Formen, in Minuten statt in einer Stunde.
Die Fälle laufen auf jedem System: Was die Formen trennt, geht durch `show`, was nur eine Form hat, vergleicht
`path_forms_of_the_system` im Skript unter dem Trenner des Systems.
**Gefunden beim Messen:** `import std.path` mit `path.join` kostete kalt 330 ms, vorhergesagt waren 10 bis 30. Meine
erste Erklärung war falsch: `.find` im Modul lud zwar `std.iter`, nach dem Umbau auf `nextIn` blieb die Zeit gleich.
Der Bisekt zeigte `.join` im Text des Nutzers: Der Loader hielt es für die Methode eines Iterators. Jetzt zählt
ein Modulname als Empfänger, wenn der Text das Wort nur vor einem Punkt und nach keinem benutzt; jede andere
Verwendung (`let path`, ein Parameter, `x.path`) lädt wie bisher, das kostet nur Zeit und fehlt nie. Danach, in
Ruhe, 20 Runden, CPU: `println(1)` 311 ms, `path.join` 446, also +135. Das meiste davon sind die generischen
`Pattern`-Aufrufe, `startsWith` allein bringt schon rund +100 (Debug-Build). Offen bleibt: `"abc".find("b")` lädt
weiter `std.iter`, `.find` ist beides.
Mutanten (32 über `std.path`, 6 über den Loader): getötet außer MM (die Abkürzung am Anfang von `relative` war
wirkungslos, gestrichen), WC und WP (`1:a` normalisiert mit und ohne Volumen gleich, jetzt über `parent`). MP überlebt
nur auf POSIX, dort gleichwertig. Eine Vorhersage war falsch: `stem("")` ist leer, nicht `.`; das Differential
bestätigt das. Rot-Lauf: 13 von 14 rot gegen S7g2, `path_lives_in_its_module` grün, `join` war schon unbekannt.
Fälle 721 → 735, Tests 366.

**Ergebnis S7g4 (2026-11-07).** `std.fs` trägt `File` (`Reader`, `Writer`, `Seek`, `Closeable`), `OpenOptions`,
`readText`, `readBytes`, `writeText`, `writeBytes`, `appendText`, `lines` und `exists`, alles in Script über sechs
Natives (Format 40). `fs.open`, `read`, `write`, `seek` und `close` gehen über `call.w`, andere Tasks laufen also
weiter. Ein Abbruch beendet einen Dateiaufruf nicht (Lyric 5 §Files Regel 5): `nativeCancels` ist jetzt von
`nativeWaits` getrennt, ein Abbruch wirkt beim nächsten echten Warten. `File.close` führt keine eigene Prüfung: Lyric 5s
`File` sagt `Closed`, die Antwortzahl trägt es. Die Kosten stehen vor dem Start fest (`aFilesCallsChargeBeforeTheyStart`,
exakte Budgets). Der Runner kennt `//! in-temp-dir`.
**Gefunden:** Ein Lambda, das in `using` plus `return`, in if/else aus Returns oder in einem `match` aus Block-Armen
endete, wurde abgelehnt (SEM0017/SEM0001), ebenso `let x = if (c) { return 1 } else { 2 }`. Lyric 5 nimmt das alles
(Gegenprobe). Ein Wertblock, der nicht herauskommt, ist jetzt `never` (§7 Regel 10); mein erster Patch an einer
Sonderstelle ist dafür wieder raus.
**Eine falsche Annahme:** VB (`nativeToItsEnd` aus) überlebte, ich hielt das für ein Zeitfenster. Tatsächlich weckt
der Abbruch die Task, `call.w` läuft von vorn, und bei `open` fällt das nicht auf. Bei `read` geht ein Stück verloren.
Der Fall `a_cancelled_task_finishes_its_file_call` bricht jetzt ab, während genau ein `read` läuft; VB liefert dort
`fghij` statt `abcde`. Der Fall hängt nicht am Timing.
Kaltstart, 20 Runden in Ruhe, Median CPU: `println(1)` unverändert 320 ms, `import std.fs { exists }` von 322 auf
519, also +197, weil `std.fs` nun `std.io` lädt (Debug-Build). Auch wer nur `exists` braucht, zahlt das; gemessen wird
am Ende von S7g noch einmal.
Mutanten (27 über `std.fs`, 15 über die VM): getötet außer GA, GB, GC, wie vorhergesagt: ein ausgelassenes `close`
sieht man unter Linux nicht. VK tötet der Konsolenfall `bytes_cut_while_a_read_waits`, `deliverBytes` ist derselbe Weg.
Keinen Mutanten gibt es für ein fehlschlagendes `close` und für `writeAll` bei `k == 0`: Beides lässt sich von
einem Skript aus nicht auslösen. Rot-Lauf gegen S7g3: 17 von 18 rot, grün nur `a_lambda_with_a_using_gives_its_value`,
ein Ablehnungsfall, der vorher schon ablehnte. Fälle 735 → 753, Tests 367.

**Ergebnis S7g5 (2026-11-07).** Verzeichnisse in `std.fs`: `metadata`, `createDir`, `remove`, `removeDir`, `rename`, `canonicalize`,
`absolute`, `readDir` mit `DirEntry`, `createDirAll`, `removeAll`, `copy`, `walk`, `tempDir`, `tempFile`, in Script über
zwölf neue Natives (Format 41). `fs.exists` wird zu `metadata`, die Antwort trägt Größe und vier Bits in einer Zahl.
`Metadata.modified` kommt mit `std.time` in S7h. Der Runner kennt `//! symlink:`; wo das System keine Links zulässt,
meldet er eine NOTE und der Fall gilt als bestanden.
**Gefunden, in der Sprache:** `s.startsWith("a")` unter einem geschriebenen `throws IoError` wurde abgelehnt (SEM0034).
Ein Aufruf auf `P :: [Pattern]` vereinte die Mengen aller Implementierungen, auch die des Funktionswerts, der alles
werfen darf. Jetzt merkt sich die Wurfmenge eines Generischen je Aufruf das offene Mitglied (`Through`), und
`substituted` löst es am Aufrufer über die Bindung auf; außerhalb eines Generischen gilt die Vereinigung über alle
Implementierungen (§6 Regel 5). Fünf neue Fälle in `06-errors`. Bleibt konservativ, siehe P37:
`s.split("/").count()` unter einem geschriebenen `throws` gilt weiter als „wirft alles“.
**Gefunden, in den Tests:** `aFilesCallsChargeBeforeTheyStart` aus S7g4 war nur auf Windows rot: Der Pfad stand
ungeschützt im Assemblertext, seine Backslashes waren dort Escapes. Lokal nachgestellt mit einem Backslash in `TMPDIR`:
vor der Korrektur beide Budgettests rot, danach alle grün. Der Windows-Lauf von S7g4 endete am Teststep, seine Fälle
liefen dort also noch nicht.
Kaltstart, 20 Runden in Ruhe, Median CPU: `println(1)` 323 → 322 ms, `import std.fs { exists }` 521 → 694, also +173
(vorhergesagt: etwa 650, 44 ms zu wenig), Debug-Build. Das Modul trägt jetzt viel, und jeder Import zahlt alles.
Mutanten (40 über `std.fs`, 20 über VM und Checker): Überlebt haben wie vorhergesagt HE und JM (ein schreibgeschützter
Pfad lässt sich im Fall nicht verlässlich machen), HM (`absolute` scheitert nur ohne Arbeitsverzeichnis), IQ (die
Antwort ist nie 0, außer bei „weder noch“ der Größe 0), XA–XD (Rennen, Windows, ein ausgelassenes `close`), JV und JW
(Lockerungen, die sich mit einem einzigen Typparameter nicht zeigen). Rot-Lauf gegen S7g4: 17 von 21 rot, grün die vier
Ablehnungsfälle, die vorher schon ablehnten. Fälle 753 → 774, Tests 368. Ein Verzeichnisname, der kein UTF-8 ist, wird
zu einem `IoError` ohne den inneren `Utf8Error` (`dirNext`); ein Skript kann so einen Namen nicht selbst anlegen, also
gibt es dafür keinen Fall.

**Ergebnis S7g6 (2026-11-07).** `fs.glob(pattern)` in Script, ohne neue Natives. Lyric 5 hat kein `glob`, die API ist
hier also **eigene Entscheidung, zum Prüfen** (§12 Regel 24): jeder Pfad einmal, in Bytereihenfolge des Texts; `*`, `?`,
`[abc]`, `[a-z]`, `[!abc]`; `**` als ganzer Teil, als letzter Teil alles darunter, nicht der Ort selbst; ein Trenner am
Ende verlangt Verzeichnisse; ein Punktname nur für einen Teil mit Punkt, `**` geht nicht hinein; `**` folgt keinem Link,
die anderen Teile schon; ein Teil ohne Platzhalter wird das System gefragt, nicht im Verzeichnis gesucht; was nicht da
ist, ist kein Treffer, jeder andere Fehler sein `IoError`; ein offenes `[` und `**` neben anderem sind `InvalidInput`.
`..` wird lexikalisch aufgelöst, wie `path.join` es tut, also auch über einen Link hinweg: So verhält sich
`std.path`, `glob` erbt das. Vorbild: Pythons `glob` und die Shell; ein Escape gibt es nicht, `[*]` trägt ein `*`.
**Beim Lesen gefunden, nicht durch einen Fall:** Über `**/q/**/b` kam `q/q/b` doppelt, `**/` zählte einen Link auf ein
Verzeichnis nicht mit, `*/` schon. Beides ist behoben, je mit Fall.
**Eine teure Benennung:** Kaltstart erst +283 ms statt der vorhergesagten +20 bis +40. `namesIter` las in `this.take(`
den Adapter `.take` und lud `std.iter` bei jedem `import std.fs`. Nach dem Umbenennen +41 ms, gemessen unter Last: In
diesem Lauf lag auch `println` bei 440 statt 322 ms, die Absolutzahlen taugen also nicht, nur der Abstand (A 1000,
B 1041). Die Falle bleibt für jedes `std`-Modul, siehe P38.
**Windows:** Der erste vollständige Lauf dort zeigte einen Fehler im Runner: `os.symlink` macht ohne vorhandenes Ziel
einen Dateilink, und ein Dateilink auf ein Verzeichnis antwortet „permission denied“. Der Runner kennt jetzt
`//! symlink-dir:`.
Mutanten (38 über `std.fs`): Überlebt haben GE, GG (nur auf Windows sichtbar), GF (`**/**` zusammenzufassen spart nur
Zeit), GX, KB (ein anderer Fehler als „nicht da“ lässt sich nicht portabel erzeugen) und KC, das ich falsch vorhergesagt
hatte: `NotFound` hat keine unteren Bits, der Wächter zählt also nur bei anderen Fehlern. KM überlebte zuerst
unvorhergesehen; `ab*b.txt` auf `ab.txt` tötet ihn jetzt. Rot-Lauf gegen S7g5: 0 von 9 grün. Fälle 774 → 783, Tests 368.

**Ergebnis S7h1 (2026-11-07).** S7h ist vor dem Bau in sechs Teile geschnitten, nicht in die zuerst notierten drei:
S7h1 `args`, `exit` und das CLI; S7h2 der Rest von `std.os`; S7h3 `os.signals`; S7h4 `std.process`; S7h5 `std.time`
ohne Zonen, dazu `Metadata.modified` und der Fall für `std.random.system`; S7h6 Zonen und Muster.
`args` und `exit(n)` stehen in der Prelude (Format 42, Natives `os.argCount`, `os.arg`, `os.exit`). Was hinter der Datei
steht, gehört dem Skript, auch was wie eine Option aussieht; ein Paket nennt keine Datei und trennt mit `--`; `check`
führt nichts aus und lehnt alles hinter seiner Datei ab (§14 Regeln 1, 2, 4; §12 Regel 25). `exit` ist ein eigenes
Ergebnis des Laufs, `Outcome.Exit`: Es nimmt denselben Weg wie ein erschöpftes Budget (die Marke `-2`), beendet jede
Task, führt kein `defer` aus und schreibt, was die Konsole hält.
**Vorhersage daneben:** Ich hatte erwartet, das CLI müsse Lyric 5s `exit` rufen, weil das Ende von `main` auf einen
Lesejob warte. Mutant LL (der Code wird einfach zurückgegeben) blieb grün, und mit offen gehaltener Eingabe endete der
Lauf nach 0,3 s. Der direkte Aufruf ist gestrichen.
Mutanten (12): alle getötet außer LL, der zur Änderung führte. LF baute zuerst nicht (`found` war verengt), LF2 stirbt
wie vorhergesagt. Rot-Lauf gegen S7g6: 10 von 11 rot; `check_takes_one_file` war schon grün, die Regel ist neu
aufgeschrieben, nicht neu gebaut. Fälle 783 → 794, Tests 368 → 370.

**Ergebnis S7h2 (2026-11-07).** Der Rest von `std.os` (Format 43, zehn Natives): `os.args()`, `env`, `envs`, `setEnv`,
`cwd`, `setCwd`, `exit`, `platform`, `arch`, `homeDir`, `tempDir`, `hostname`, `cpuCount`, `pid` (§12 Regel 26).
`cwd`, `setCwd` und `hostname` warten wie ein Dateiaufruf; `envs` und `setEnv` zahlen nach Bytes.
**Eine Abweichung von Lyric 5, zum Prüfen (P40):** `envs()` gibt eine Liste von Paaren in Bytereihenfolge der Namen
zurück, keine `Map`. Vorhergesagt waren +40 bis +100 ms Kaltstart für `import std.os`, gemessen +270. Die Bisektion
fand das Wort `Map`: Der Lader lädt `std.collections` für jedes Modul, das es nennt, also für jedes Programm mit
`import std.os`. Mit Paaren bleiben unter Last etwa +100 ms (A ohne std.os 481, B 574; `println` lag in diesem Lauf bei
472–498 statt 322). Der Rest ist das Übersetzen des Moduls selbst: Ohne `envs` ändert sich nichts mehr.
**Beim ersten Lauf gefunden:** Ein `std`-Modul, das einen Prelude-Namen verdeckt (`os.exit`), warnte mit SEM0153. Damit
wurde jedes Programm mit `import std.os` nicht gecacht. Ein `std`-Modul warnt jetzt nicht mehr; der Import beim Nutzer
warnt weiter.
Mutanten: 18 schnelle über `std.os`, 10 über VM und Prüfer. Überlebt haben OB (ein Name mit `=` vorn kommt nur unter
Windows vor), OH und OR (`cwd` und `hostname` scheitern nicht portabel), alle wie vorhergesagt. VE überlebte gegen die
Vorhersage: Der Fall prüfte nur „eine der drei Plattformen“, und `homeDir` fragt dieselbe Zahl. Jetzt prüft der Fall
Windows gegen den Trenner, VE stirbt. Rot-Lauf gegen S7h1: 0 von 13 grün. Fälle 794 → 807, Tests 370 → 371.
**S7h3 und S7h4 getauscht:** Zuerst `std.process`, dann `os.signals`. So kann ein Fall ein echtes Signal an ein Kind
schicken.

**Ergebnis S7h3 (2026-11-08).** `std.process` (Format 44, sieben Natives, §12 Regel 27): `Command` mit `spawn`,
`output` und `status`, `Child` mit `wait`, `kill` und `signal`, `ExitStatus`, `Output`, die Pipes als `Reader`/`Writer`.
Dazu `os.Signal` in `std.os`. Start, Lesen, Schreiben, Schließen und Warten laufen als Wartejob wie ein Dateiaufruf.
Lesen, Schreiben und Warten enden beim Abbruch. Der Start zahlt nach den Bytes von Programm, Argumenten, Variablen und
Verzeichnis. Vor dem Start wird geschrieben, was die Konsole hält, damit ein Kind mit geerbtem Strom danach schreibt.
**Zwei Regeln am Lader:** Ein `std`-Modul, das ein Modul mit Recht importiert (`std.process` → `std.os`), fragt kein
Recht an; das Recht fragt der Import beim Nutzer an. Und der Konformanzläufer gibt den Fällen den Pfad des geprüften
Binarys als `LYRIC_SCRIPT_UNDER_TEST`: Das Kind eines Falls ist ein Script.
**Bekannte Grenze (P41):** Ein Lesen, das ein Abbruch beendet, läuft als Lyric-5-Job weiter und kann die nächsten
Bytes nehmen, die dann verloren sind. Regel 27 schreibt das hin.
Mutanten: 16 schnelle über `std.process`, 10 über VM und Lader. Überlebt haben PB und PC (Lyric 5 prüft Namen selbst,
mit derselben Meldung), PG (Lyric 5s `wait` schließt die Eingabe selbst), PI und PJ (kein Fall hängt daran, dass
`output` stderr schließt oder die Eingabe leert) und QG (das Budget eines Lesens prüft kein Fall), alle wie
vorhergesagt. QH überlebte gegen die Vorhersage: Ein leeres Kind gibt `std.process` nie heraus. Jetzt prüft ein
Unit-Test Bytecode, der aus einem leeren Kind liest; QH stirbt. Rot-Lauf gegen S7h2: 0 von 14 grün.
**Kaltstart weit daneben (P42):** In Ruhe `println` 332 ms, mit `import std.os` 384, mit `import std.process` 571.
Vorhergesagt waren +40 bis +100 gegen `std.os`, gemessen +187. Kein Name lädt ein weiteres Modul nach. Die Bisektion
fand die Schnittstellen: Ohne `:: [Reader, …]` und `:: [Writer, …]` an den Pipes kostet das Modul 445. Jede der
beiden allein kostet in einem Nutzermodul nichts, beide zusammen +110. Und schon `import std.io { ByteBuffer }` mit
einer Nutzung kostet +100: Der Preis liegt bei jeder übersetzten Klasse, die beide Schnittstellen erfüllt, und galt
schon vor diesem Slice. Die Ursache ist offen: Das Binary hat keine Symbole für perf.
Fälle 807 → 821, Tests 371 → 373.

**Ergebnis S7h4 (2026-11-08).** `os.signals(s…)` (Format 45, ein Native, §12 Regel 28): ein `Channel<Signal>` mit 16
Plätzen, Recht `os`. Dahinter liegt die Anmeldung von Lyric 5. Ein Job des Hosts nimmt die Signale aus ihrem Kanal und
gibt sie dem Script-Kanal als Script-Werte: `std.os` reicht eine Form jeder Variante mit, die VM braucht also keinen
Typ im Modulkopf. Das Schließen beendet die Anmeldung sofort, über einen `closer` am Script-Kanal wie in Lyric 5. Das
Ende des Laufs schließt jede offene Anmeldung. Solange eine offen ist, wartet ein Lauf, dessen Aufgaben alle warten,
auf ein Signal statt mit RT0018 zu enden. Ein Signal kommt an, während die Aufgaben warten oder wechseln.
Ein Fall schickt einem Kind-Script `User1` an zwei Kanäle, schließt sie nacheinander, und das dritte `User1` beendet das
Kind. Unter Windows ist `signal` dort `Unsupported`.
Mutanten: 10 über VM und `std.os`, alle wie vorhergesagt. Überlebt haben SC (das Ende des Laufs schließt nichts; die CLI
endet ohnehin, nur eine Einbettung merkt es), SE (kein Fall liefert ein `Other`, die Nummern sind nicht portabel), SH
(`std.os` gibt immer acht Formen) und SJ (ein geschlossener Kanal, den keiner liest). Rot-Lauf gegen S7h3: 0 von 3
grün. Kaltstart `import std.os` +4 ms. Fälle 821 → 824, Tests 373 → 374.

**Ergebnis S7h5a (2026-11-08).** Der Grund von `std.time` (Format 46, zwei Natives, §12 Regel 29), Recht `os`.
`Duration` bleibt im Prelude, damit `sleep` ohne Import wartet. Ihre Arithmetik, Vergleiche, Hash, `Default`, der
Text nach Go und `parse` hängen in `std.time` per `extend` an ihr: wer nichts davon nennt, zahlt nichts. `parse` zählt
abwärts, damit die kleinste Spanne erreichbar bleibt. `Instant` liegt in einem eigenen kleinen Modul
`std.time.instant`, das `std.time` per `pub import` weitergibt. So lädt `std.fs` für `Metadata.modified` nicht den
Kalender von S7h5b. `Monotonic` liest die Uhr des Laufs, dieselbe, die seine Timer halten. `fs.metadata` gibt die
Änderungszeit als Text in einem Halter zurück. Dazu kommt ein Fall für `std.random.system`: zwei Kind-Läufe ziehen
zwei Ströme.
Mutanten: 16 über VM, `std.time`, `std.time.instant`, `std.fs` und `std.random.system`, alle getötet wie vorhergesagt.
Rot-Lauf gegen S7h4: 7 von 8 rot. Der Fall für `random.system` war schon grün, er ist neu, die Regel nicht.
Kaltstart: `import std.fs` +13 ms gegen S7h4, `import std.time` +58 ms gegen `println` (vorhergesagt +60 bis +120).
Fälle 824 → 832, Tests 374.

**Ergebnis S7h5b (2026-11-08).** Der Kalender von `std.time` (§12 Regel 30), ganz in Script, ohne neue Natives
(Format bleibt 46). Enthalten: `Date` (proleptisch gregorianisch, Jahre über 9999 mit `+`), `Time`, `Weekday`,
`TimeError` mit allen drei Arten von Lyric 5, `Zone.utc` und `Zone.fixed`, `DateTime` an seinem Offset und strenges
RFC 3339. `Instant` bekommt Text und `parse` per `extend` aus `std.time`; `std.time.instant` bleibt klein. Die Tage
rechnen nach Hinnant. Gleichheit von `DateTime` vergleicht auch den Offset, wie in Lyric 5: dieselbe Ortszeit an zwei
Offsets ist zweierlei. Zonen einer Datenbank, `withZone`, `zoneInfo` und die Muster folgen in S7h6.
Mutanten: 18 über `std.time`, alle getötet. Zwei Fallzeilen kamen vor dem Mutantenlauf dazu, weil zwei Mutanten sonst
sicher überlebt hätten (Offset in der Gleichheit, zweite Ziffer).
Rot-Lauf gegen S7h5a: 6 von 6 rot.
Kaltstart: `import std.time` +103 ms gegen S7h5a, vorhergesagt waren +30 bis +90. Die Vorhersage war verrechnet: der
Preis wächst linear mit der Quelle (etwa 0,23 ms je Zeile, 225 → 669 Zeilen), weil die eingebettete std bei jedem
kalten Lauf übersetzt wird. Das gehört zu P21 (S7k).
Fälle 832 → 838, Tests 374.

**Schnitt S7h6 (2026-11-08).** S7h6 teilt sich in zwei Teile. S7h6a bringt die Zonen mit Regeln, S7h6b die Muster.
Entschieden nach Empfehlung: Die Daten einer Zone (TZif, POSIX-Regel, Datenbank unter `TZDIR`, `TZ` für `local`)
liest und hält Lyric 5. Script hält nur einen Griff darauf und fragt „Offset und Kürzel zur Nanosekunde N“ ab. Die
Auflösung einer Ortszeit (Lücke vorwärts, Überlappung früher) rechnet Script selbst, nach dem Code von Lyric 5.
Die andere Möglichkeit wäre ein eigener TZif- und POSIX-Leser in Script gewesen. Das hieße zwei Leser für ein Format
und doppelte Fehlermeldungen, die auseinanderlaufen. Die Muster (`format`, `parseWith`) sind reine Textlogik über
Feldern, die Script schon hat. Sie werden deshalb in Script portiert, nicht über ein Native gereicht.

**Ergebnis S7h6a (2026-11-08).** Zonen mit Regeln (§12 Regel 31), Format 47. Drei Natives: `time.zone` legt einen
leeren Griff an. `time.zoneOpen` wartet und füllt ihn aus einer von vier Quellen (`load`, `fromTzif`, `fromPosix`,
`local`). `time.zoneAt` gibt zu einer Nanosekunde Offset und Sommerzeit, das Kürzel in einem Halter. Eine feste
Zone, auch `UTC` aus der Datenbank, bleibt ohne Griff. Neu sind `ZoneInfo`, `Zone.isFixed`, `offsetAt` und `infoAt`,
außerdem `DateTime.zone`, `plusDays`, `withZone` und `zoneInfo`. Zonen sind gleich nach Name, Offset und Art.
Abweichung von Lyric 5: Script reicht die Zeit als Nanosekunden ans Native. Eine Ortszeit jenseits der Jahre eines
`Instant` (oder binnen eines Tages vor ihren Enden) läuft deshalb in Script über und panickt mit LYS-RT0002, wo
Lyric 5 weiterliest. Ein eigener Fall hält das fest.
Gefunden: Ein `string`, der als `Any`-Argument an ein Native geht, kommt verpackt an, und `textOf` liest dann "".
Die POSIX-Regel bekommt deshalb einen eigenen `string`-Parameter.
Mutanten: 16 über VM und `std.time`, alle getötet. Zwei Mutanten trafen mehr Fälle als vorhergesagt: `"CET"` allein
ist keine Regel ohne Sommerzeit, sondern ein Fehler, und `at()` liest `zoneInfo`.
Rot-Lauf gegen S7h5b: 4 von 4 rot.
Kaltstart: `import std.time` +114 bis +141 ms gegen S7h5b (zwei Läufe, 20 und 30 Runden), vorhergesagt waren +15 bis
+45. `println` allein kostet +14 bis +19 ms. Abzüglich dessen sind es etwa 0,8 ms je neuer Zeile statt 0,23: Die
Auflösung kostet mehr als ihre Länge. Das ist ein Befund zu P21 (S7k), dort wird nach Phase gemessen.
Fälle 838 → 842, Tests 374.

**Ergebnis S7h6b (2026-11-08).** Die Muster von UTS #35 (§12 Regel 32), ganz in Script, ohne Native (Format bleibt
47). `format` und `parseWith` folgen dem Code von Lyric 5 Feld für Feld. Die Fehlermeldungen von `TimeError` sind die
von Lyric 5. Eine Abweichung ist entschieden: Lyric 5 liest drei Felder nicht zurück, die es selbst schreibt, nämlich
`ZZZZ` (`GMT+02:00`), `ZZZZZ` bei UTC (`Z`) und ein Jahr mit Vorzeichen (`-0044`). Seine Regel sagt aber „reads the
same fields back“. Script folgt der Regel und liest alle drei. Gemeldet als lyric#690; folgt Lyric 5, fällt die
Abweichung weg. Ein `ParseError` für ein Datum oder eine Uhrzeit, die es nicht gibt, trägt die Meldung von `Date.of`
bzw. `Time.of` als Detail, wie `DateTime.parse` in Script.
Fälle: der Fall von Lyric 5, portiert, und einer für das Zurücklesen und die Ränder. Eine Zeile (`12:05 am`) kam vor
dem Mutantenlauf dazu, weil der Mutant `h % 12 → h` sonst sicher überlebt hätte.
Mutanten: 22 über `std.time`, alle getötet, jeder mit genau den vorhergesagten Fällen.
Rot-Lauf gegen S7h6a: 2 von 2 rot.
Kaltstart: `import std.time` +416 ms gegen S7h6a, vorhergesagt waren +60 bis +130. Phasenzeiten in einer Kopie mit
Zeitmessern, für `std.time` mit 669, 791 und 1160 Zeilen (S7h5b, S7h6a, S7h6b): Laden 45/55/140 ms, Prüfen
280/345/525, Erzeugen 34/41/74, Verifizieren 24/29/67. Das Prüfen wächst linear, etwa 0,5 ms je Zeile im
Debug-Compiler; zusammen ist es etwa 1 ms je Zeile. Das Wachstum ist also nicht überlinear. Falsch war die Schätzung
von S7h5b (0,23 ms je Zeile), nicht die späteren Messungen. Ein kalter Lauf mit `import std.time` braucht im
Debug-Build jetzt etwa 1,2 s, aus dem Cache nicht. Das gehört zu P21 (S7k): erst den Release-Build messen, dann
Rümpfe nur prüfen, wo sie gebraucht werden, oder die std vorübersetzt mitliefern (11 std, mit `pack`).
Fälle 842 → 844, Tests 374.

**Schnitt und APIs S7i (2026-11-08).** S7i teilt sich in vier Teile: S7i1 `std.test` (die Asserts), S7i2 `std.csv`,
S7i3 `std.log`, S7i4 `std.cli`. `std.test` folgt Lyric 5. Für `csv`, `log` und `cli` hat Lyric 5 keine Vorlage, dort
sind es Ring-Pakete (Lyric 5 10 B1). Ihre APIs entscheidet dieser Schnitt nach Empfehlung (12 Um: je **eine** API).
Die verworfenen Wege stehen dabei.

- **`std.csv` (S7i2)** folgt der Form von Lyric 5s Formatmodulen `json` und `toml`. **`parse(text, options =
  CsvOptions { }): string[][]`** liest RFC 4180. Datensätze enden an CRLF oder LF, der letzte Zeilenumbruch ist
  frei. Ein Feld in `"…"` hält Trenner, Zeilenumbrüche und `""` für ein Anführungszeichen. Leere Zeilen zählen
  nicht, wie in Go. Ein BOM am Anfang wird übersprungen, weil Excel ihn schreibt. Ein Anführungszeichen in einem
  Feld ohne Anführung, ein offenes Anführungszeichen, Text nach dem schließenden und ein Datensatz mit anderer
  Feldzahl als der erste werfen **`CsvError { line, column, detail }`** mit der Meldung `"{detail} at
  {line}:{column}"`, wie `JsonError` und `TomlError`. **`format(rows, options): string`** schreibt RFC 4180. Es
  setzt ein Feld in Anführungszeichen, wenn es den Trenner, ein `"`, CR oder LF hält, und beendet jeden Datensatz
  mit CRLF. **`CsvOptions { separator: char = ',', crlf: bool = true }`**, `crlf = false` schreibt LF.
  Verworfen:
  - ein lesender Strom über `Reader`: eine zweite API für dasselbe; Skripte lesen ihre Datei ganz (`fs.readText`).
  - Datensätze als `Map` über der Kopfzeile, wie Pythons `DictReader`: eine Zeile über `rows[0]`.
  - `decode<T>` über `Codable`: das Paar gehört zu `codec` (S10), und für CSV hat es kein Format gefordert.
  - Lazy Quotes wie in Go: ein zweiter Lesemodus.
- **`std.log` (S7i3)**: die Stufen **`Level { Debug, Info, Warn, Error }`** wie in Go `slog`. Dazu `debug(message)`,
  `info`, `warn` und `error`, außerdem `setLevel(level)` (Vorgabe `Info`) und `enabled(level): bool`. Eine Zeile ist
  `LEVEL message`, `INFO server started`, und geht nach stderr. **`setSink(sink: fn(string) -> void)`** lenkt sie um,
  in eine Datei, einen Test oder eine Liste. Ohne Zeitstempel: Wer ihn will, schreibt ihn in die Meldung, und
  journald, systemd und CI setzen ihren eigenen. Ein Zeitstempel hieße außerdem `std.time` in jedem Programm, das
  loggt (+1,2 s kalt im Debug-Build, P21). Kein Recht.
  Verworfen:
  - Felder als Schlüssel und Wert (`slog`): f-Strings tragen sie.
  - Logger je Name wie in Python: eine zweite Ebene für Skripte.
  - die Stufe aus einer Umgebungsvariable (`RUST_LOG`): sie gäbe `std.log` das Recht `os`; ein Skript liest
    `os.env` selbst.
- **`std.cli` (S7i4)**: ein Bauer wie Go `flag`, Rust `clap` als Builder oder Deno `parseArgs`. **`Cli.new(name,
  about)`**, dann
  - `.flag(name, short, help)`,
  - `.option(name, short, help, default = null)`,
  - `.positional(name, help, optional = false)`,
  - `.rest(name, help)`,
  - `.command(name, about): Cli` für Unterbefehle,
  - `.version(text)`.

  `cli.parse(args): Args` (`args` ist der Wert des Prelude, 12 Regel 25) gibt
  - `flag(name): bool`,
  - `option(name): ?string`,
  - `positional(name): ?string`,
  - `rest(): string[]`,
  - `command(): ?(string, Args)`.

  Gelesen werden `--name value`, `--name=value`, `-o value`, `-ovalue` und gebündelte Flags `-vq`; `--` beendet die
  Optionen. `--help`/`-h` schreibt die Hilfe, aus den Angaben erzeugt, nach stdout und endet mit 0. `--version`
  schreibt die Version, wo eine gesetzt ist. Was nicht passt, schreibt `error: …` und die Zeile `usage:` nach
  stderr und endet mit 2, wie Go und clap. **`cli.tryParse(args)`** wirft stattdessen **`CliError`** für Tests und
  Hosts. Werte sind Text; Zahlen liest `int.parse`.
  Verworfen:
  - eine Deklaration über ein Struct mit Attributen (Swift ArgumentParser, clap derive): Script hat noch keine
    Attribute (P43) und keine Reflexion (S10).
  - Typen je Option: ein zweites Typsystem neben `parse`.
  - wiederholte Optionen als Liste: ein Wert je Name, der letzte gilt.

**Ergebnis S7i1 (2026-11-08).** `std.test` mit den Asserts von Lyric 5 (§12 Regel 33), ganz in Script: `assertEq`,
`assertNotEq`, `assertTrue`, `assertFalse`, `assertNull`, `assertNotNull`, `assertClose`, `assertLess`,
`assertGreater`, `assertContains`, `assertEmpty`, `assertThrows` und `fail`. Die Meldung ist `got 2, expected 3`,
beide Werte, wie `Debug` sie schreibt. Lange Werte bekommen den ersten Unterschied darunter, wie in Lyric 5: die erste
Zeile, die abweicht, sonst ab 40 Zeichen zusammen das erste Zeichen mit Ausschnitt und Marke. Zwei Abweichungen von
Lyric 5, beide mit Uhr: Ohne Attribute schreibt Script `got 2` statt `xs.length() = 2` (`@callerExpr`, P43, S11), und
`assertContains` nimmt keinen `string` mit `char` (P44, S11). `assertPanics`, Subtests und der Runner kommen mit
`lyric-script test` (S11): Eine Panik beendet in Script den Lauf auch in einem Task (10 Regel 2), sie kann also nur ein
Runner fangen, der jeden Test in einem eigenen Lauf hält.
Fälle: drei. Einer zeigt, dass gehaltene Asserts weitergehen, einer jede Meldung, einer die Unterschiede. Die
Unterschiede wurden vorher mit einem Orakel in Python gerechnet.
Mutanten: 20 über `std.test`, alle getötet, jeder mit genau den vorhergesagten Fällen.
Rot-Lauf gegen S7h6b: 3 von 3 rot.
Kaltstart: `import std.test` (206 Zeilen) +110 ms gegen `hello`, vorhergesagt waren +100 bis +250. Das sind etwa
0,5 ms je Zeile, wie bei `std.time` (P21).
Fälle 844 → 847, Tests 374.

**Ergebnis S7i2 (2026-11-08).** `std.csv` (§12 Regel 34), ganz in Script, wie entschieden. Zwei Entscheidungen kamen
beim Bauen dazu: Ein Datensatz aus einem leeren Feld wird `""` geschrieben, weil eine leere Zeile kein Datensatz ist
(wie Pythons `csv`; Go schreibt die leere Zeile und liest sie nicht zurück). Ein Feld mit einem BOM steht in
Anführungszeichen, sonst verlöre das erste Feld ihn beim Lesen. Damit gilt das Zurücklesen für Datensätze gleicher
Breite mit mindestens einem Feld, und die Regel sagt das so. Ein CR allein ist ein Zeichen des Feldes, wie in Go.
Spalten zählen in Zeichen, nicht in Bytes wie bei `JsonError` in Lyric 5, weil Script über Zeichen liest. Ein
Anführungszeichen, CR oder LF als Trenner panikt (`LYS-RT0008`).
Fälle: vier. Der Fall für die Fehlerorte bekam vor dem Mutantenlauf eine CRLF-Zeile, einen Umbruch am Ende und
einen BOM, sonst hätten drei Mutanten sicher überlebt.
Mutanten: 23 über `std.csv`, alle getötet, jeder mit genau den vorhergesagten Fällen.
Rot-Lauf gegen S7i1: 4 von 4 rot.
Kaltstart: `import std.csv` (198 Zeilen) +39 ms gegen `hello`, vorhergesagt waren +60 bis +150. Die Maschine lief
in dieser Stunde schneller (`hello` 0,34 s statt 0,46 s), so sind es etwa 0,2 ms je Zeile.
Fälle 847 → 851, Tests 374.

**Ergebnis S7i3 (2026-11-08).** Zwei Teile.
S7i3a: Sichtbarkeit für Bindungen. `std.log` braucht Zustand, den nur es selbst schreibt: die Schwelle und die Senke.
Script lehnte `private let` und `private var` auf Modulebene ab (`LYS-PAR0053`, 02 D2 aus S2). Damals waren die
äußersten `let` und `var` nur Anweisungen des Skripts. Seit S5 sind sie die Bindungen eines Moduls (04 Regel 3), und
Lyric 5 gibt ihnen ein Sichtbarkeitswort (`pub let`). Entschieden nach Empfehlung: Eine Bindung nimmt die Wörter wie
eine Deklaration (04 Regel 5, 02 D2 mitgeändert). Eine private Bindung schreibt und liest nur ihr eigenes Modul, bei
einem Muster jeder Name. Dabei fiel auf, dass `m.x` die Sichtbarkeit einer Bindung bisher gar nicht prüfte; der
Import tat es.
Verworfen: der Zustand in der Instanz einer privaten Klasse hinter einer öffentlichen Bindung. Das wäre ein Umweg um
eine Lücke, die Lyric 5 nicht hat, und die Bindung bliebe sichtbar.
S7i3b: `std.log` (§12 Regel 35), wie entschieden. `Debug` eines Enum schreibt `Level.Info`, `Display` `INFO`.
Nebenfund P45: Eine Zuweisung durch einen Modulnamen (`kept.count = 5`) meldet `LYS-SEM0002` „nothing in scope is
named 'kept'“.
Fälle: zwei in 04 (eine private Bindung bleibt in ihrer Datei, mit `stderr-has:` für Import und Zugriff; eine Bindung
nimmt ein Wort), zwei für `std.log`; der Fall `visibility_before_a_statement` nimmt jetzt `pub println(…)`. Ein
Unit-Test.
Mutanten: 15 über Parser, Prüfer und `std.log`, alle getötet, jeder mit den vorhergesagten Fällen. PC traf
zusätzlich den Test, der jedes std-Modul kompiliert, weil `std.log` selbst `private var` nutzt.
Rot-Lauf gegen S7i2: 4 von 4 neuen rot, die zwei alten Kontrollfälle grün.
Kaltstart: `import std.log` (75 Zeilen) +9 ms gegen `hello`, vorhergesagt waren +15 bis +60. Beide Messungen nach
S7i1 lagen unter der Vorhersage; die Schätzung je Zeile aus `std.time` (0,5 ms) ist für kleine Module zu hoch.
Fälle 851 → 855, Tests 375.

**Ergebnis S7i4 (2026-11-08).** `std.cli` (§12 Regel 36), ganz in Script, wie entschieden. Beim Bauen kamen dazu:
`tryParse` wirft für `--help` und `--version` einen `CliError` der Art `Help` bzw. `Version` mit dem Text, wie clap
(`ErrorKind::DisplayHelp`); so liest ein Test oder ein Host die Hilfe, ohne dass der Lauf endet. Optionen dürfen
nach Argumenten stehen (GNU `getopt_long`), `-` allein ist ein Argument. Ein `Cli` mit Befehlen hat keine Argumente
und umgekehrt; was ein Befehl nach sich liest, liest sein eigener `Cli`, benannt `git add`. Eine Deklaration, die
zweideutig liest (Name oder Kurzform doppelt, `help`, `version`, `-h`, ein Pflichtargument nach einem optionalen,
Argumente neben Befehlen), und eine Frage an `Args` nach einem nicht deklarierten Namen paniken (`LYS-RT0008`): Das
ist ein Fehler des Skripts, nicht der Kommandozeile.
Fälle: acht. Die Spalten der Hilfe wurden vorher mit einem Orakel in Python gerechnet.
Mutanten: 28 über `std.cli`, alle getötet. Eine Vorhersage war als unsicher markiert (K17: der Fall mit Exit 0
sieht einen Zeilenumbruch mehr am Ende nicht, weil der Läufer ihn hinnimmt); getötet hat K17 der Fall der Hilfe.
Rot-Lauf gegen S7i3: 8 von 8 rot.
Kaltstart: `import std.cli` (477 Zeilen) +130 ms gegen `hello`, vorhergesagt waren +40 bis +200, etwa 0,27 ms je
Zeile.
Fälle 855 → 863, Tests 375. **S7i ist damit fertig**: `std.test`, `std.csv`, `std.log`, `std.cli`.

**Schnitt und Erwartung S7j (2026-11-08, vor der ersten Änderung geschrieben).** Gemessen wird mit dem Bench von
Messpunkt 1 (`fib`, `loop`, `objects` als `.lyrsasm`), dazu zwei Programme im Quelltext: `fibsrc` (fib(30) in Script)
und `sortby` (100 000 Zahlen über `sortBy` mit einer Lambda, P26). **Hauptmaß ist die Zahl der Maschinenbefehle**
(cachegrind, `I refs`): Sie hängt nicht von der Last der Maschine ab. Eine parallele Sitzung lastet die Kerne
gerade aus, und WSL2 hat keine Hardware-Zähler. Die Wandzeit kommt abwechselnd gemessen dazu, als Nebenmaß. Jeder Lauf
muss sein Orakel liefern (lyric#667 ist offen).
Befund vor der Änderung, Release-Build von S7i4: `fib` 2,84·10⁹ Befehle, etwa 400 je Aufruf; `loop` 3,09·10⁹, etwa
60 je VM-Befehl. Je Aufruf entfallen etwa 56 auf `List<CallFrame>` (`push` ist ein Aufruf in die Instanz-Einheit von
`std.collections`, ohne LTO nie eingebettet; `pop` gibt ein Optional), 24 auf `Op.equals`: `ins.op == .RetS`
wird zu einem Aufruf, weil `Op :: [Equatable]` seinen Vergleich aus der Vorgabe von `std.core` holt. Dazu kommen
etwa 13 auf `spend` (ein Schreibzugriff auf `shared.budget` je Aufruf, auch ohne Grenze), 9 auf die zwei
Wachstumsprüfungen und je VM-Befehl etwa 15 auf das Holen über die `inject`-Auswahl.
Die Änderungen:
- (a) ein eigener Stapel `FrameStack` (vier `int` je Frame in einem Array) statt `List<CallFrame>`;
- (b) `match` statt `==` auf `Op` im heißen Pfad (Rücksprung, Division, bedingter Sprung, Schiebung, Listenzugriff);
- (c) Fuel nur, wo eine Grenze gesetzt ist: ein Lesezugriff statt Lesen und Schreiben;
- (d) eine Wachstumsprüfung je Aufruf;
- (e) `code[pc]` zuerst, `inject` danach, ohne den Schreibzugriff je Befehl.
Die aufgelöste Funktionstabelle entfällt: `Function` ist eine Klasse, `module.functions[a]` kopiert nichts. Fuel
bleibt bei Aufrufen und Rücksprüngen wie in 01 S5 und spec 17; es wird nur billiger, nicht verlegt.
**Erwartung:** `fib` −20 bis −30 % Befehle (300–330 je Aufruf), `fibsrc` ebenso, `sortby` −10 bis −25 %, `loop` −5
bis −15 %, `objects` 0 bis −10 %. Die Wandzeit folgt ungefähr, wenn die Last es zeigt. Die Ausgaben bleiben gleich,
und Konformanz und Tests bleiben grün.

**Ergebnis S7j (2026-11-08).** Gebaut wurden (a), (b) und (c). (e) wurde anders gebaut als geplant, (d) gar nicht.
Gemessen wurde auf Release-Builds, und jeder Lauf hat sein Orakel geliefert. Vor jedem Wurf stand eine eigene
Erwartung im Protokoll.

| Befehle (`I refs`) | `fib` | `loop` | `objects` | `fibsrc` | `sortby` |
|---|---|---|---|---|---|
| vorher (S7i4) | 2,836·10⁹ | 3,092·10⁹ | 1,854·10⁹ | 1,605·10⁹ | 4,465·10⁹ |
| erster Wurf | +21 % | +6 % | +6 % | +16 % | +4 % |
| zweiter Wurf | −9,4 % | −4,9 % | −5,0 % | −9,5 % | −12,7 % |
| **gebaut** | **2,455·10⁹ (−13,4 %)** | **2,822·10⁹ (−8,7 %)** | **1,689·10⁹ (−8,9 %)** | **1,377·10⁹ (−14,2 %)** | **3,711·10⁹ (−16,9 %)** |
| Wandzeit in s (Median aus 9, abwechselnd) | 0,143 → 0,106 | 0,109 → 0,100 | 0,122 → 0,118 | 0,077 → 0,065 | 0,209 → 0,178 |

**Für `fib` und `fibsrc` ist die Erwartung verfehlt**: Sie sanken um 13 und 14 % statt um 20 bis 30 %. `loop`,
`objects` und `sortby` liegen in ihren Spannen. Die Gründe zeigt die Annotation je Zeile:
- **Erster Wurf, teurer als vorher.** Der Stapel hielt vier `int` je Frame. `push` und `get` wurden nicht
  eingebettet: `push` hatte die Wachstumsschleife inline, `get` vier Indexprüfungen. Dazu wuchs Code ohne
  Zeilenzuordnung von 603 auf 1005 Mio. Befehle. Erst ein Stapel über `CallFrame[]`, der kalt in eigener
  Methode wächst, wurde ganz eingebettet. Das war der zweite Wurf.
- **(e) brachte im zweiten Wurf nichts.** `code[pc]` zuerst zu holen, machte die Zeile der Verzweigung teurer:
  271 statt 155 Mio. Befehle. Gebaut ist deshalb die alte Auswahl beim Holen. Der Schreibzugriff `inject = false`
  steht jetzt nur noch im Arm von `Throw`/`Rethrow`, nicht mehr je Befehl.
- **(d) brachte im Versuch nichts Messbares**: Die zwei Prüfungen vergleichen heiße Werte. Weggelassen.
- **Die Erwartung hat das Verteilen unterschätzt.** Etwa 60 Befehle je VM-Befehl fallen beim Holen, Zerlegen und
  Verzweigen an, auch ohne Aufruf, und das lag außerhalb des Schnitts. Der Aufrufpfad war also nur gut die Hälfte
  der 400 Befehle je Aufruf, nicht drei Viertel.
- **`ins.op == X` ist ein Aufruf.** Auf einem `Op :: [Equatable]` ruft Lyric 5 dafür die Vorgabe von `std.core`
  auf, statt die Zahl zu vergleichen. Im heißen Pfad umgeht `match` das; die kalten Stellen bleiben, wie sie waren.
  Ob Lyric 5 den Vergleich eines einfachen Enums selbst eingebettet senken sollte, entscheidet S7k.

**Tests und Mutanten.**
- Neuer Test: `aDeepRecursionReturnsThroughEveryFrame`. Er rekursiert 1000 Frames tief, mehr als die 256, mit
  denen der Stapel anfängt.
- 11 Mutanten über die geänderten Stellen, alle wie vorhergesagt. J4 überlebt, weil er gleichwertig ist: −2
  erreicht keinen Aufruf, solange der Lauf läuft. Die anderen zehn sind getötet.
- Bei J7 (`<<` als `>>`) stimmte nur das Ergebnis. Getötet haben ihn nicht die Fälle von 08, sondern die von
  `BigInt` und `std.process`; der einzige Fall von 08 mit `<<` prüft die Panik vor der Schiebung.
- J1 (Wachstum ohne Kopie) hing nicht, wie befürchtet, sondern lieferte ein falsches Ergebnis.

**Messung über einen Umweg.** Der Release-Build des Pakets ist eine C-Einheit von 32 MB. `zig cc -O2` braucht
dafür 207 bis 414 s, Lyric 5 bricht jeden Aufruf aber nach festen 5 min ab (lyric#699). Gebaut wurde deshalb mit
einem Wrapper um `zig`, der diese eine Einheit ohne Grenze übersetzt; siehe P46.

Fälle: 863, Tests: 376.

**Schnitt S7k (2026-11-08).** Drei Teile, je ein Commit:
- **S7k1 Messpunkt 3:** die Bench-Suite nach 14 S7, Bericht in `bench/README.md`.
- **S7k2 Kaltstart nach Phase (P21):** `hello` und die Imports der Zielprogramme, warm und kalt, auf dem
  Release-Build; Lesen, Übersetzen der std-Module, Schreiben des Caches und Laufen getrennt. Danach wird
  entschieden, was vor 1.0 billiger werden muss.
- **S7k3 Schreiben über einen Modulnamen (P45):** Lyric 5 §4 lesen, dann den Schreibzugriff erlauben oder mit
  eigenen Worten ablehnen.

**Erwartung S7k1 (vor dem ersten Messlauf geschrieben; nur 4.6 wurde vorher einmal gelaufen, um die Größen zu
kalibrieren).** Die Suite hat acht Programme, jedes einmal als Script-Quelltext (`bench/src`) und einmal als
4.x-Programm (`bench/v46`). Derselbe Algorithmus, dieselbe Ausgabe, und Python rechnet das Orakel unabhängig von
beiden VMs nach.

| Programm | Inhalt |
|---|---|
| B1 `fib` | fib(32), wie Messpunkt 1 |
| B2 `loop` | wie Messpunkt 1 |
| B3 `objects` | wie Messpunkt 1 |
| B4 `words` | 100 000 Wörter in einem `StringBuilder` gebaut, gespalten und in einer `Map<string, int>` gezählt |
| B5 `sort` | 50 000 Zahlen in der natürlichen Ordnung sortiert, wie jede Sprache es schreibt |
| B6 `sortby` | dasselbe mit einem Vergleich als Lambda |
| B7 `map` | 100 000 Schreib- und 400 000 Lesezugriffe auf eine `Map<int, int>` |
| B8 `strings` | 700 000 Zahlen in einen `StringBuilder` geschrieben |

Zum Aufbau:
- Script läuft warm aus dem Cache, so wie 4.6 Bytecode läuft, den `lyrc` vorher gebaut hat. Gemessen wird der
  Release-Build von S7j.
- Wo es von Messpunkt 1 handgeschriebenen Bytecode gibt, läuft er zum Vergleich mit. Der Abstand zeigt, was der
  Compiler gegen ihn verliert.
- Kalibriert ist auf 0,5–0,85 s für 4.6, auf derselben belasteten Maschine.

Die Hauptzahl ist das geometrische Mittel über B1–B8, brutto, gegen den Ratchet von 5×. Daneben steht das Mittel
über B1, B2, B3 und B6: Dort bleibt die Arbeit in beiden Sprachen in der VM. B5, B7 und B8 rufen in Script
native Typen auf, die 4.6 in Bytecode schreibt. Das ist ein echter Vorteil der neuen Laufzeit, aber kein Maß für
die VM.

| Programm | Script erwartet | Verhältnis erwartet |
|---|---|---:|
| B1 `fib` | 0,13–0,19 s: Der Quelltext kostet ~1,5× die Befehle von Hand (`fibsrc`: ~510 statt ~350 je Aufruf) | **3–4,5×** |
| B2 `loop` | 0,10–0,20 s, schwächerer Code als der verschmolzene Sprung von Hand | **4–7×** |
| B3 `objects` | 0,12–0,18 s | **3–5×** |
| B4 `words` | 0,08–0,20 s; `split` als Iterator, je Wort ein `next` | **3–7×** |
| B5 `sort` | 0,015–0,04 s: Die Liste sortiert nativ, der Rest ist Erzeugen und Prüfsumme | **15–40×** |
| B6 `sortby` | 0,05–0,09 s: ~780 000 Vergleiche, je einer ein VM-Aufruf | **7–13×** |
| B7 `map` | 0,05–0,15 s: `Map` ist nativ | **6–15×** |
| B8 `strings` | 0,15–0,35 s: `append(i)` geht über `Display` | **2–5×** |
| `empty` warm | 3–20 ms (unsicher: die Prelude lädt seit S7c Script-Module aus dem Cache) | — |

- **Mittel B1–B8: 5–9×**, der Ratchet hält also knapp. **Mittel über die VM-Programme: 4–6×**, auf der Kippe.
- Die Rangfolge nach Verhältnis: B5 > B7 ≈ B6 > B2 ≈ B4 > B3 > B1 ≈ B8.
- Die Kontrolle bricht nicht, weil das Orakel geschlossen nachrechenbar ist. Ein Lauf, der wegen lyric#667
  scheitert, zählt als INVALID. Erwartet werden 0 solcher Läufe, weil die Programme aus einer Kopie im
  Linux-Dateisystem laufen. Vom Pfad `/mnt/c` aus scheiterten `words` und `map` kalt 20 von 20 Mal, mit
  `'' names no type` und `'Self' names no type`.

**Lauf 1 (2026-11-08, Release f20cd9d, 9 Runden plus Aufwärmrunde, Last 0,77–0,94).** Alle 210 Läufe gültig.

| Programm | Script | 4.6 | Verhältnis (brutto) | erwartet |
|---|---:|---:|---:|---:|
| `empty` | 4,4 ms | 62 ms | — | 3–20 ms |
| B1 `fib` | 0,143 s | 0,440 s | 3,07× | 3–4,5× |
| B2 `loop` | 0,202 s | 0,636 s | **3,15×** | 4–7× |
| B3 `objects` | 0,153 s | 0,457 s | 2,99× | 3–5× |
| B4 `words` | 0,186 s | 0,546 s | **2,93×** | 3–7× |
| B5 `sort` | 0,012 s | 0,581 s | 48,4× | 15–40× |
| B6 `sortby` | 0,081 s | 0,538 s | **6,64×** | 7–13× |
| B7 `map` | 0,226 s | 0,822 s | **3,64×** | 6–15× |
| B8 `strings` | 0,269 s | 0,727 s | 2,70× | 2–5× |
| **Mittel B1–B8** | | | **4,77×** | 5–9× |
| Mittel B1, B2, B3, B6 | | | 3,72× | 4–6× |

**Der Ratchet ist verfehlt**: 4,77× statt ≥ 5×. Das ist weniger als 2× daneben, der Plan wird also nicht neu
geschnitten. Das Austrittskriterium von S7 („Messpunkt 3 ≥ 5×") hält damit aber nicht. Der handgeschriebene
Bytecode von Messpunkt 1 läuft im selben Lauf 4,23× (`fib`), 6,33× (`loop`) und 4,09× (`objects`). Die Lücke
liegt beim Compiler, nicht bei der VM. Drei Annahmen der Erwartung waren falsch:
- **Der Compiler senkt `while` schlecht.** `loop` braucht aus dem Quelltext 11 VM-Befehle je Durchlauf, von Hand
  5:
  - Jede Zuweisung als Anweisung kopiert ihren Wert noch in ein Register, das niemand liest.
  - `i += 1` lädt die 1, statt `add.imm` zu nehmen.
  - Vergleich und Sprung sind zwei Befehle, keiner der verschmolzenen.
  
  `add.imm` und `jump.lt.i` gab es schon, aber nur für `for (i in a..b)`. Die Programme spiegeln die 4.x-Fassungen
  und schreiben `while`. Sie werden nicht nachträglich auf `for` umgeschrieben; das hieße, den Ratchet
  schönzurechnen.
- **`Map` ist nicht nativ**, wie die Erwartung annahm, sondern in Script geschrieben (`std/collections.lyrs`,
  std source-first). Ein Lesezugriff `m[k]` sind vier VM-Aufrufe: `index` → `get` → `__hashOf`, `place`.
- **4.6 lief schneller als bei der Kalibrierung** (0,44–0,82 s statt 0,49–0,84), weil die Maschine ruhiger war.

Ein Werkzeugbefund kam dazu. Der Release-Build scheitert beim **Übersetzen** abhängig von den Pfadlängen
(lyric#667), unter valgrind auch aus der Linux-Kopie. Die VM-Läufe aus dem Cache waren in Lauf 1 alle gültig.
Ab jetzt füllt deshalb der Debug-Build desselben Stands den Cache (`--prefill`). Der Schlüssel enthält Quelle,
Version und Format, nicht das Profil, und das Release-Binary führt nur noch den Bytecode aus.

**S7k1b, Senkungen im Codegen.** Vier Änderungen:
- Eine Zuweisung als Anweisung schreibt ihren Wert nirgendwohin.
- `x + k`, `k + x`, `x - k`, `x += k` und `x -= k` mit einem Literal `k`, das in 16 Bit passt, werden zu `add.imm`.
  Der Überlauf wird gleich geprüft.
- Ein Vergleich `<`, `<=`, `>`, `>=` auf `int` oder `char` in der Bedingung von `if`, `while` oder `do-while`
  springt selbst. Dafür kam zuerst `jump.le.i` neben `jump.lt.i`, Format 48; das Ergebnis unten nimmt die Op
  wieder heraus (Entscheidung G), und das Format bleibt 47. Die Operanden werden weiter von links nach rechts
  gelesen.
- Eine literale Bedingung springt immer oder nie; das betrifft das `while (true)` hinter `while let`.

Fuel bleibt gleich: ein Rücksprung je Durchlauf.

**Erwartung S7k1b (vor dem ersten Lauf geschrieben).** Die Zahl der Befehle (cachegrind) mit warmem Cache,
gegen f20cd9d:

| Programm | vorher | Erwartung | Grund |
|---|---:|---|---|
| `loop` | 4,873·10⁹ | **2,9–3,4·10⁹ (−30 bis −40 %)** | 6 statt 11 VM-Befehle je Durchlauf, nahe am Bytecode von Hand (2,82·10⁹) |
| `fib` | 3,333·10⁹ | −12 bis −20 % | innerer Aufruf 10 statt 13 VM-Befehle, Blatt 3 statt 4 |
| `objects` | 3,300·10⁹ | −15 bis −20 % | Aufbau 6 statt 9 Befehle je Knoten, Lauf 8 statt 11 |
| `words` | 3,372·10⁹ | −3 bis −10 % | Die Arbeit liegt in `append`, `split` und `Map`, die std-Module senken mit |
| `sort` | 0,123·10⁹ | 0 bis −5 % | Start und natives Sortieren |
| `sortby` | 1,760·10⁹ | −3 bis −10 % | `totalCompare` und der Aufruf der Lambda |
| `map` | 3,650·10⁹ | −5 bis −15 % | die Sondierschleife von `Map.place` |
| `strings` | 5,208·10⁹ | −3 bis −10 % | `append` über `Display` |

- **Wandzeit, Lauf 2:** Mittel B1–B8 **5,0–5,6×**; der Ratchet hält also knapp. Mittel B1, B2, B3, B6 **4,3–4,6×**.
- **Prüfung:** Konformanz 863/863. Unit-Tests, die eine genaue Disassemblierung vergleichen, können brechen;
  erwartet werden 0–5 solcher Fälle, dazu ein neuer Test je Senkung.

**Ergebnis S7k1b (2026-11-09).** Gebaut wie beschrieben. Prüfung: Konformanz 863/863, ein Unit-Test brach
(`registersAreGivenBack` las `x + 3` als drei Befehle, jetzt `x * 3`), vier neue Tests für die Senkungen und
einer für Fuel. Die neuen Tests sind auf f20cd9d 5/5 rot. Von elf Mutanten wurden neun getötet, wie
vorhergesagt. K9 (`jump.le.i` verbraucht rückwärts kein Fuel) überlebte zunächst, wie als unsicher
vorhergesagt; der neue Test `aFusedComparisonPaysItsBackwardJump` tötet ihn jetzt. K11 (`k + x` ohne
Immediate) überlebt wie vorhergesagt, er ändert nur die Form.

Befehle (cachegrind, warmer Cache, Prefill aus dem Debug-Build):

| Programm | f20cd9d | S7k1b | Änderung | erwartet |
|---|---:|---:|---:|---|
| `loop` | 4,873·10⁹ | 3,553·10⁹ | **−27,1 %** | −30 bis −40 % |
| `fib` | 3,333·10⁹ | 2,962·10⁹ | −11,1 % | −12 bis −20 % |
| `objects` | 3,300·10⁹ | 2,801·10⁹ | −15,1 % | −15 bis −20 % |
| `words` | 3,372·10⁹ | 3,559·10⁹ | **+5,6 %** | −3 bis −10 % |
| `sort` | 0,123·10⁹ | 0,111·10⁹ | −9,5 % | 0 bis −5 % |
| `sortby` | 1,760·10⁹ | 1,661·10⁹ | −5,6 % | −3 bis −10 % |
| `map` | 3,650·10⁹ | 3,750·10⁹ | **+2,7 %** | −5 bis −15 % |
| `strings` | 5,208·10⁹ | 5,488·10⁹ | **+5,4 %** | −3 bis −10 % |

`words`, `map` und `strings` wurden langsamer, obwohl ihr Bytecode kürzer wurde. `strings` hat drei VM-Befehle
je Durchlauf weniger, und keine einzige std-Funktion wuchs. Der Weg zur Ursache, je mit Erwartung vorab:
- **Prefill?** Nein. f20cd9d mit dem eigenen Debug-Build als Prefill trifft die alten Zahlen auf 0,01 %.
- **Wo?** Der Zuwachs liegt ganz in `runTask`, in C-Code ohne Lyric-Zeile (627 → 934·10⁶ in `strings`).
  callgrind je Maschinenbefehl zeigt mehr Stack-Spills (+185·10⁶) und Register-`mov`s (+156·10⁶). Der
  Dispatch-Kopf hat 24 statt 20 Befehle, und der `MoveR`-Arm mit der Kartenmarkierung lädt zwei Werte mehr vom
  Stack. Sein Lyric-Code ist unverändert.
- **Der neue Arm?** Nein. Variante M faltet `jump.le.i` in den Arm von `jump.lt.i`: `words`, `map` und
  `strings` bleiben gleich, `fib` und `loop` werden schlechter.
- **Die verschobenen Ordnungszahlen?** Nein. Variante E hängt die Op ans Ende des Enums und lässt alle alten
  Nummern stehen: gleich wie S7k1b.
- **Der Compiler-Code in derselben C-Einheit von 32 MB?** Nein. Variante C nimmt S7k1b mit dem `codegen.lyr`
  von f20cd9d: auf 0,01 % gleich wie S7k1b.
- **Jede Änderung an der VM?** Variante R nimmt f20cd9d mit einer unbenutzten Op und einem Arm `pc += 1` und
  trifft f20cd9d auf 0,01 %. Das schloss aber nichts aus, ein Fehler im Aufbau: R lief den alten Bytecode, alle
  anderen Varianten den neuen. R sagt nichts über ein Binary, das neuen Bytecode ausführt.
- **Das Binary oder der Bytecode?** Die Kontrolle mit gleichem Text: dieselben `.lyrsasm` von Messpunkt 1
  (`fib`, `loop`, `objects`) auf jedem Release-Build. R trifft f20cd9d genau. S7k1b, E und C liegen gleich
  darüber: `fib` +7,2 %, `loop` +9,2 %, `objects` +13,7 %. M liegt noch höher (`fib` +11,7 %). Es ist das Binary.
- **Der Fuel-Pfad des Arms?** Nein. Variante F, ein Arm ohne Fuel (nur als Experiment, rückwärts unsicher),
  liegt bei S7k1b.

Das Bild: Jeder Code für `jump.le.i` in `runTask` lässt den C-Compiler die ganze Dispatch-Schleife schlechter
zuteilen, ob als eigener Arm, gefaltet oder ohne Fuel-Pfad. Das trifft Arme, die er nicht berührt. Ein trivialer
Arm tut es nicht. Das ist die Empfindlichkeit, die schon S7j zeigte (Dispatch ≈ 60 Befehle je VM-Op, damals
außerhalb des Schnitts). Die Zuteilung der Dispatch-Schleife wird zu P47.

**Lauf 2 (2026-11-09, Release S7k1b, Prefill aus dem Debug-Build, 9 Runden plus Aufwärmrunde).** Alle Läufe
gültig, Prefill 9/9.

| Programm | Script | 4.6 | Verhältnis (brutto) | Lauf 1 |
|---|---:|---:|---:|---:|
| B1 `fib` | 0,137 s | 0,422 s | 3,08× | 3,07× |
| B2 `loop` | 0,116 s | 0,616 s | 5,33× | 3,15× |
| B3 `objects` | 0,147 s | 0,448 s | 3,05× | 2,99× |
| B4 `words` | 0,189 s | 0,532 s | 2,81× | 2,93× |
| B5 `sort` | 0,011 s | 0,576 s | 50,4× | 48,4× |
| B6 `sortby` | 0,085 s | 0,535 s | 6,33× | 6,64× |
| B7 `map` | 0,246 s | 0,795 s | 3,24× | 3,64× |
| B8 `strings` | 0,285 s | 0,729 s | 2,55× | 2,70× |
| **Mittel B1–B8** | | | **4,97×** | 4,77× |
| Mittel B1, B2, B3, B6 | | | 4,22× | 3,72× |

Erwartet waren 5,0–5,2× und 4,3–4,5×. Der Bytecode von Hand, also unveränderter Text, fiel von Lauf 1 auf Lauf 2:
`fib` 4,23 → 3,72×, `objects` 4,09 → 3,66×. Die schlechtere Zuteilung kostet an der Uhr mehr, als ihre Befehle
zeigen. Der Ratchet ist um Haaresbreite verfehlt.

**Entscheidung G (nach Empfehlung).** `jump.le.i` fällt wieder heraus. Die VM ist byte-gleich mit f20cd9d, das
Format bleibt 47. Ein verschmolzener Vergleich braucht nur `jump.lt.i`:
- `x < y` springt mit `jump.lt.i x, y`; `x > y` mit vertauschten Operanden.
- `x >= y` und `x <= y` sind die Verneinungen davon. Soll der Sprung fallen, wo `x < y` *nicht* hält, springt
  `jump.lt.i` über einen einfachen `jump`.
- `while (i < n)` hat damit weiter einen Befehl an der Rückkante. Der Weg über den `jump` kostet einen Dispatch
  mehr, nur auf einem der beiden Pfade.

Verworfen:
- **Eigener Arm** (S7k1b), **gefaltet in `jump.lt.i`** (M), **Op am Ende des Enums** (E): alle drei verschieben
  die Zuteilung gleich oder schlechter.
- **Arm ohne Fuel-Pfad** (F): verschiebt sie genauso und ist rückwärts unsicher.
- **`jump.le.i` nur vorwärts mit einer Regel im Verifier**: Sie war der nächste Schritt, falls der Fuel-Pfad
  stört. Nach F ist sie hinfällig, denn schon der Vergleich stört.
- **Die Dispatch-Schleife umbauen**, damit ihre Zuteilung nicht mehr an einzelnen Armen hängt: Das ist P47, ein
  eigener Schnitt und nicht Teil einer Senkung im Compiler.

**Ergebnis G (2026-11-09).** Prüfung: 381 Tests, Konformanz 865/865 (mit den zwei Fällen von S7k3), `fmt` sauber.
Zwei Tests passen sich an: `everyComparisonJumpsBothWays` zählt jetzt beide Formen, den direkten Sprung und den
Sprung über einen `jump`. `aFusedComparisonPaysItsBackwardJump` prüft eine `<=`-Schleife über den `jump`. Vier
Mutanten, alle getötet, je von Tests und Konformanz: Richtung verkehrt (19 Tests / 610 Fälle rot), Ziel des
Übersprungs eins zu weit (7 / 134), `<=` ohne Tausch (2 / 26), `>=` vertauscht (6 / 177). Die `.lyrsasm` von
Messpunkt 1 laufen auf dem Build von G genau wie auf f20cd9d.

| Programm | f20cd9d | S7k1b | G | G gegen f20cd9d |
|---|---:|---:|---:|---:|
| `loop` | 4,873·10⁹ | 3,553·10⁹ | 3,232·10⁹ | **−33,7 %** |
| `fib` | 3,333·10⁹ | 2,962·10⁹ | 2,864·10⁹ | −14,1 % |
| `objects` | 3,300·10⁹ | 2,801·10⁹ | 2,470·10⁹ | −25,1 % |
| `words` | 3,372·10⁹ | 3,559·10⁹ | 3,303·10⁹ | −2,0 % |
| `sort` | 0,123·10⁹ | 0,111·10⁹ | 0,105·10⁹ | −14,8 % |
| `sortby` | 1,760·10⁹ | 1,661·10⁹ | 1,524·10⁹ | −13,4 % |
| `map` | 3,650·10⁹ | 3,750·10⁹ | 3,486·10⁹ | −4,5 % |
| `strings` | 5,208·10⁹ | 5,488·10⁹ | 5,122·10⁹ | −1,6 % |

Vorhergesagt waren für G: `loop` 3,0–3,3·10⁹, `fib` −8 bis −14 %, `objects` −15 bis −22 %, `words` −3 bis −8 %,
`sort` und `sortby` −5 bis −10 %, `map` −3 bis −10 %, `strings` −4 bis −8 %. `objects`, `sort` und `sortby` liegen
darüber, `words` und `strings` knapp darunter. Kein Programm liegt über f20cd9d, jedes unter S7k1b.

**Läufe 3 und 4 (2026-11-09, Release G, Prefill aus dem Debug-Build von G, je 9 Runden plus Aufwärmrunde).**
Lauf 4 wiederholt Lauf 3 mit demselben Binary, um Drift der Maschine vom Binary zu trennen. Alle Läufe gültig,
Prefill je 9/9. Verhältnis brutto, 4.6 gegen Script:

| Programm | Lauf 1 (f20cd9d) | Lauf 2 (S7k1b) | Lauf 3 (G) | Lauf 4 (G) |
|---|---:|---:|---:|---:|
| B1 `fib` | 3,07× | 3,08× | 3,54× | 3,40× |
| B2 `loop` | 3,15× | 5,33× | 4,56× | 4,87× |
| B3 `objects` | 2,99× | 3,05× | 2,88× | 2,93× |
| B4 `words` | 2,93× | 2,81× | 3,16× | 3,13× |
| B5 `sort` | 48,4× | 50,4× | 49,6× | 43,4× |
| B6 `sortby` | 6,64× | 6,33× | 7,41× | 7,30× |
| B7 `map` | 3,64× | 3,24× | 3,50× | 3,51× |
| B8 `strings` | 2,70× | 2,55× | 2,76× | 2,82× |
| **Mittel B1–B8** | 4,77× | 4,97× | **5,18×** | **5,13×** |
| Mittel B1, B2, B3, B6 | 3,72× | 4,22× | 4,31× | 4,34× |
| von Hand: `fib`, `loop`, `objects` | 4,23 / 6,33 / 4,09× | 3,72 / 6,41 / 3,66× | 4,45 / 6,31 / 3,38× | 4,20 / 6,20 / 3,45× |

Vorhergesagt für Lauf 3 waren 5,2–5,6× und 4,4–4,8×. **Der Ratchet hält**, in beiden Läufen, aber am unteren
Rand. Lauf 4 trifft Lauf 3 je Zelle auf 3–6 %, mit Ausnahme von `sort`, das bei 12 ms im Rauschen des Starts liegt.
Zwei Zellen folgen ihren Befehlen nicht:
- `loop` aus dem Quelltext: 0,131–0,139 s auf G gegen 0,116 s auf S7k1b, bei 9 % weniger Befehlen und gleich
  vielen Dispatches (60,05·10⁶ indirekte Sprünge in beiden).
- `objects` von Hand läuft auf G 17 % langsamer als in Lauf 1 auf f20cd9d, bei gleichem Text, gleicher VM-Quelle
  und gleichen Befehlen auf 10⁻⁶.

Das ist das Layout des Binarys, nicht die Zahl der Befehle: Der Compiler liegt in derselben C-Einheit, und jede
Änderung an ihm verschiebt die Adressen der Dispatch-Schleife. Die Sprungsimulation von valgrind kann das nicht
zeigen. Ihr Modell für indirekte Sprünge verfehlt in beiden Builds 99,9 %. Zähler der Hardware gibt es unter WSL
nicht, deshalb endet die Suche hier und geht in P47 ein. S7k1 schließt mit G und dem Mittel von Lauf 3.

Methodisch folgt daraus: Ein Befehlsvergleich zwischen zwei VM-Ständen misst die Zuteilung mit. Eine Senkung im
Compiler wird gegen dieselbe VM gemessen (Variante C). Eine Änderung an der VM wird mit unverändertem Text
gemessen, also mit den `.lyrsasm`, nicht mit dem Bytecode des neuen Compilers.

**Erwartung S7k2 (vor dem ersten Lauf geschrieben).** Gemessen wird der Release-Build von G, aus einer Kopie im
Linux-Dateisystem, je 11 Läufe abwechselnd. Kalt heißt mit leerem Cache, warm mit dem Cache, den die erste
Runde füllt. Dazu kommen die Befehle eines kalten Laufs unter callgrind. Gemessen werden `hello` und die beiden
Zielprogramme aus 02, die dafür als `examples/targets/topwords.lyrs` (`std.fs`) und `rename.lyrs` (`std.fs`,
`std.path`, `std.process`) geschrieben wurden.

| Programm | kalt erwartet | warm erwartet |
|---|---|---|
| `hello` | 55–90 ms: Der Debug-Build braucht ~430 ms, Release sollte 5–8× schneller sein. **Ratchet ≤ 50 ms verfehlt** | 4–6 ms |
| `topwords` | 110–220 ms | 6–15 ms |
| `rename` | 140–280 ms | 6–15 ms |

Erwartet waren außerdem diese Anteile am kalten `hello`: Prüfen 50–65 %, Parsen 15–25 %, Codegen und
Verifier 10–20 %, Cache und Lauf unter 5 %.

**Ergebnis S7k2 (2026-11-09).** Die Erwartung war zu pessimistisch.

| Programm | kalt | warm | Befehle kalt |
|---|---:|---:|---:|
| `hello` | **35,5 ms** | 4,6 ms | 237,5·10⁶ |
| `rename` | 87,0 ms | 22,1 ms (mit dem Start von `git`) | 657,6·10⁶ |
| `topwords` | — | — | stürzt ab |

- **Beide Ratchets halten**: kalt ≤ 50 ms und warm ≤ 10 ms (11 Perf).
- **`topwords` übersetzt der Release-Build nicht.** In jedem Verzeichnis und in jedem von 23 Läufen gibt es
  einen SIGSEGV in `Checker.resolveNamed`: `lyr_str_eq` liest einen String, den der Sammler schon freigegeben
  hat. Das ist dieselbe Familie wie lyric#667, diesmal unabhängig vom Pfad; der Fall steht dort als Kommentar.
  Der Debug-Build übersetzt und läuft das Programm. Damit ist #667 für 1.0 ein Blocker (P48).
- **Wohin die Befehle gehen** (callgrind, inklusive). Die Anteile überlappen, weil der Checker die Module der
  Prelude selbst parst und speichert:
  - Prüfen 71 %, davon die Inferenz der Fehlermengen allein 17 % (`checkThrows`, ein Fixpunkt über alle
    geladenen Funktionen).
  - Parsen 25 %.
  - **Cache schreiben 24 %, davon 21 % in `opNumber`.** Für jede Instruktion baute `Op.all()` das Array aller
    Operationen neu, dann wurde darin linear gesucht.
  - Codegen 4 %.

  Nach Herkunft des Codes: Laufzeit (Sammler) 37 %, libc (Speicher füllen und kopieren) 21 %, `Map` und
  `SipHash` der std 23 %.

**S7k2b.** `opNumber` liest die Nummer zur Übersetzungszeit aus den Varianten
(`comptime for (v in variants<Op>())`, `op is v`, `v.index`; Lyric 5 09 D5). Ein neuer Test prüft jede Nummer
gegen ihren Platz.

| Programm | Befehle kalt vorher | nachher | erwartet | kalt vorher | nachher |
|---|---:|---:|---|---:|---:|
| `hello` | 237,5·10⁶ | 187,5·10⁶ | **−21 %** (erwartet −18 bis −24 %) | 36,2 ms | **30,1 ms** |
| `rename` | 657,8·10⁶ | 497,8·10⁶ | −24 % (erwartet 520–580·10⁶) | 94,0 ms | 75,6 ms |

Die Messung lief am selben Ort und zur selben Zeit, jeweils mit Last unter 1,0 zu Beginn. Die
Cache-Dateien beider Binaries sind byte-gleich. Die zwei Mutanten (Nummer + 1, Nummer modulo 64) tötet je
derselbe Satz von 4 Tests. Die Konformanz tötet keinen davon, anders als für den ersten vorhergesagt: Jeder
Fall läuft mit leerem Cache aus dem Modul im Speicher, die Suite liest ihren Cache also nie zurück. Den Weg
über den Cache prüfen nur die Unit-Tests von `bytecode.lyr`.

Entscheidung (nach Empfehlung): **Vor 1.0 muss für den Start nichts weiter billiger werden**, die Ratchets
halten mit Abstand. Die nächsten Hebel bleiben verzeichnet, mit Uhr bei der Messung zu 1.0 (S15):
- die Inferenz der Fehlermengen (17 %)
- der Sammler (37 %)
- `Thrown.none()`, das bei jedem Aufruf drei Listen anlegt
- `nativeNamed`, eine lineare Suche, die je Native einen `NativeInfo` baut

**S7, Abschluss (2026-11-09).** Abgleich der Bereichszeilen 12 Um, Src und der Einzelheiten der
Standardbibliothek gegen den Code. Gebaut sind:
- **Module:** `iter`, `collections` (`Map`, `Set`, `Deque`, `Heap`), `fmt`, `math` mit `BigInt`, `numbers`,
  `bytes`, `io`, `fs` mit `glob`, `path`, `process`, `os` mit `signals`, `time`, `random`, `test`, `cli`,
  `log` und `csv`. `core` und `string` liegen in der Prelude, die Task-Typen seit S6 ebenfalls.
- **Namen und Formen** nach Lyric 5s std, je Slice in Spec 12 Regeln 2–36.
- **Zahlen:** Typkonstanten am Typ (`int.max`), Weltkonstanten in `math`.
- **Container:** `+`, `xs * n`.
- **I/O:** Go-Form über `Bytes`, ein `IoError { kind }`, das `Command`-Struct.
- **Strings:** Länge in Bytes, `s[i]`, `Pattern`.
- **Rechte:** die feste Rechtetabelle.
- **Kostenregeln mit Test** für die Natives von `BigInt`, `Bytes`, Konsole, Dateien, Verzeichnissen, Pfaden
  und Prozessen.
- **Aus früheren Meilensteinen:** Array-Muster, `Hashable`, `is int[]` als Prüfstein der Listen-Deskriptoren
  (`typeOf` selbst mit `reflect`), `e.suppressed()`, `eprintln`, `args`, `exit`, `Coroutine :: Iterator`,
  `for` über jedes Iterable, Tasks, Koroutinen und Kanäle als Interfacewerte, `IoError` für `readLine`,
  `os.signals`.

Abweichend entschieden: `Map` und `Set` liegen in Script über einem nativen Index, nicht ganz in der VM
(P27).

Mit Uhr woanders:
- die Kostenregeln der älteren Natives `sort`, `repeat`, `replace`, `split`, `+` und `*` (P33, S8)
- die Kennzeichnung „Callback darf nicht warten“ (S8, mit den Callbacks)
- `@Test`, Subtests, `@Bench` und die Attribute (P43, S11)
- `string :: Contains<char>` (P44, S11)
- `encoding`, `codec`, `json`, `toml`, `regex`, `compress`, `hash`, `crypto`, `net`, `uri`, `http`, `term` und
  `reflect` (S10)
- die Werkzeugzeilen von 12 (S11–S13)

**Austrittskriterium erfüllt:** Messpunkt 3 hält mit 5,18× und 5,13×. Die Zielprogramme Terminal-Werkzeug und
Automatisierung laufen als `examples/targets` in der CI auf allen vier Plattformen, jedes mit nur den Rechten,
die es importiert, und ohne Rechte mit `LYS-CAP0001`.

Gefunden über die letzten Slices:
- Ein Schreibzugriff über einen Modulnamen sprach von einem unbekannten Namen (P45, lyric#705).
- `jump.le.i` verschob die Registerzuteilung der VM (P47).
- Das Schreiben des Caches baute für jede Instruktion die Liste aller Operationen.
- Der Release-Build übersetzt `topwords` nicht (P48, lyric#667): Für 1.0 ist das ein Blocker.

Lehren:
- Ein Befehlsvergleich zwischen VM-Ständen braucht unveränderten Text als Kontrolle.
- Eine Wiederholung mit demselben Binary trennt Drift vom Binary.
- Die Konformanz liest ihren Cache nie zurück; diesen Weg prüfen nur die Unit-Tests.

382 Tests, 865 Fälle; Bytecode-Format 47.

## S8 — Slices (Plan, Entwurf 2026-11-09)

Ziel aus der Meilensteintabelle: **Sicherheit und Einbettung** — eine VM, die ein Host hält, mit
Instanzen, die er unter Rechten und Budget aufruft, aus Lyric 5 und über die C-ABI. Quellen: 01 S1–S6,
S8–S11 (S7 ist S9); 07 Wait, N6, N8; 11 Co, Thr, Emb, Hst, Perf, std; 06 für `PermissionError` und
die Ergebnisform; 09 At für `@Requires`. Mit Uhr aus früheren Meilensteinen hierher:
- Fortsetzen nach `.Suspended` (S1f)
- `.Error` an der Grenze (S4, E6)
- Bereiche auf Rechten und Rechte von Host-Modulen (S5)
- das eingebettete Warten, das Anhalten der Instanz samt Tasks über das Budget, Callbacks aus Natives
  (S6)
- die Kostenregeln der älteren Natives (P33) und die Frage, ob Zuteilungen sich addieren (P34)
- die Fehlermenge einer Host-Implementierung (P14)
- das Feld `owner` im Objektkopf (S1e)

**Bestand (vor dem Plan gelesen):**
- Gebaut sind die groben Rechte mit Abfrage, `--allow` und `-A` (17 Regel 1), Fuel, das einen Lauf anhält
  (S1f), und `charge` für die Natives von S7f–S7h.
- Es fehlen ganz:
  - Instanz, `resume`, `abort`, Deadline
  - Allokationsbudget, Instanz-Seed, Eigentum und tiefe Kopie
  - Bereiche, Host-Rechte, Host-API
  - `call`/`start`/`step`, eine Lyric-5-API, eine C-ABI über `lyrs_abi_version` hinaus
  - Beispiel-Hosts

Der CLI-Lauf ruft heute `run(module, entry, args, fuel, argv)` direkt.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S8a Instanz und Ergebnis** | Paket `lyric_script` als Bibliothek: `Vm` (geteilter, unveränderlicher Code, Cache-Verzeichnis vom Host) und `Instance` (Globals, Scheduler, Ressourcen-Register); `vm.load(source)` übersetzt mit Cache (01 S10) und führt den Top-Level-Code aus; `vm.loadTrusted(bytes)`; `inst.call(name, args)` → `CallResult` `.Ok(v)` · `.Error(e)` (Typname, Meldung, Ursachen, Backtrace) · `.Panic(p)` · `.Suspended` · `.Aborted` · `.Stale` (01 S11); **nach einer Panik bleibt die Instanz benutzbar** (Frames weg, Globals bleiben); Werte an der Grenze: Skalare, `string`, Listen und Maps davon (der Rest über Handles, S8f); der CLI-Lauf geht über dieselbe API | Lyric-5-Tests der API; Konformanz unverändert grün |
| **S8b Budget** | Fuel **und/oder** Deadline je Aufruf (01 S5a), an denselben Prüfstellen; `.Suspended` hebt Frame-Stack und Tasks auf, `inst.resume(budget)` setzt fort, `inst.abort()` wirkt immer, auch auf geparkte Tasks, ohne `defer`, und schließt die Ressourcen der Instanz (01 S5b, 07 N8); eine angehaltene Instanz nimmt nur `resume`/`abort` an; P34 entscheiden (Zuteilungen addieren sich, oder das Ergebnis sagt, was der nächste Schritt braucht); die Deadline in langen Schleifen der Natives; **P33**: `sort`, `repeat`, `replace`, `split`, `+`, `*` rechnen ab | Fuel-Fälle bis auf die Einheit; Kostenregel je Native mit Test; Anhalten mitten in einem Native nie |
| **S8c Speicher** | Allokationsbudget je Aufruf (`alloc`, deterministisch, Zähler im Allokationspfad der VM und der Natives; Erschöpfung wie Fuel: `.Suspended` mit Grund) und die Prozessgrenze über Lyric 5s `heap_limit` (01 S6) | Zähler je Allokationsart; Fall über der Grenze |
| **S8d Warten eingebettet** | `inst.start(f, …)` liefert ein Handle, der Host pumpt mit `inst.step()`; `call` pumpt synchron (07 Wait); dieselbe Mechanik wie `.Suspended`; ein Skript-Callback, den ein Native ruft, darf nicht warten (11 Co: Fehler mit eigenem Code) | Host-Test mit einem wartenden Task; `step` blockiert nie |
| **S8e Rechte fein** | Bereiche `--allow file=./data`, `net=host:port` (01 S1), geprüft beim Aufruf mit `PermissionError` (06), Pfade normalisiert (Symlinks, `..`, Groß-/Kleinschreibung nach Plattform); dieselben Bereiche über die API | Konformanz in 17 mit Dateien im Fallordner; die bekannten Pfadfallen je ein Fall |
| **S8f Host-API** | Attribute in Script, nur die Syntax und Art 2 (09 At; aus P43 vorgezogen, `@Test` und Art 1 bleiben bei S11/S10), mit **`@Requires`**; ein Host-Modul als `.lyrs` mit Deklarationen ohne Rumpf (Typen, Handle-Klassen; 11 Hst), `import host.<m>`; Implementierungen nach Namen registriert, beim Laden geprüft (jede Deklaration hat eine); host-definierte Rechte-Tags im selben Mechanismus wie `std` (01 S2); die Fehlermenge einer Host-Implementierung aus ihrer Deklaration (P14); Callbacks des Hosts in Script | Konformanz mit einem Test-Host; fehlende Implementierung = Ladefehler |
| **S8g Isolation, Determinismus, Threads** | jedes Objekt gehört einer Instanz (`owner`), über die Grenze nur tiefe Kopie oder `string` (01 S9; welche Typen kopierbar sind, Handles nicht — Fehler); der Instanz-Seed setzt den Hasher-Schlüssel (01 S8); eine Instanz wechselt den Thread nur, wenn sie ruht, mehrere Instanzen laufen parallel (11 Thr) | Kopie-Tests; zwei Instanzen auf zwei Threads; gleicher Seed = gleiche Reihenfolge der Hashes |
| **S8h C-ABI** | `liblyricscript` über `@Export` (11 Emb b): VM und Instanz anlegen und freigeben, laden, aufrufen mit Werten, Ergebnis lesen, Budget, `resume`/`abort`, Rechte, Host-Funktionen als C-Callbacks; Header; die Fehlerform an der C-Grenze | ein C-Test gegen die Bibliothek in CI auf allen Zielen |
| **S8i `@ScriptApi`** | Makro für Lyric-5-Hosts (Lyric 5 M9b): aus einem annotierten Lyric-5-Modul die `.lyrs`-Datei und die Registrierung (11 Hst) | ein Lyric-5-Host mit generierter API |
| **Abschluss** | Beispiel-Hosts in C und in Lyric 5 mit einem Mod unter Budget, in CI auf allen Tier-1-Zielen; **Messpunkt 4**: eingebettet VM + kleine Instanz ≤ 5 ms, leere Instanz ≤ 100 KiB, Erwartung vorab; STATUS, PR, CI, Merge, Tag `s8-complete`; Bereichszeilen gegen den Code | Beispiel-Hosts in CI; Bericht Messpunkt 4 |

Reihenfolge: a vor allem (die Instanz trägt alles Weitere); b vor c und d (dieselbe Anhalte-Mechanik);
e vor f (ein Rechte-Mechanismus); g nach a; h nach a–f; i nach f und h. **Spec**: 13 und 17 wachsen je
Slice; `PermissionError` und die Ergebnisform gehen nach 06; Attribute nach 02 und 11.
Austrittskriterium: die Beispiel-Hosts laufen in CI, Messpunkt 4 gemessen.

Offen, vor dem Bau des jeweiligen Slices nach Empfehlung zu entscheiden:
- die Werte an der Grenze (a)
- P34 (b)
- der Grund bei Erschöpfung des Allokationsbudgets (c)
- welche Typen kopierbar sind (g)
- die Form des Callbacks in der C-ABI (h)

Größe: L laut Tabelle. Mit neun Slices liegt sie eher an XL; das wird in S8a geprüft, bevor gebaut wird.

**S8a, geteilt (2026-11-12).** Gelesen gegen den Code: Heute lebt der Zustand eines Laufs (`RunShared`:
Globals, Tasks, Timer, Budget, Deskriptoren) nur während `run`. Eine Funktion im Modul kennt nur die Zahl
ihrer Slots, nicht ihre Typen. Drei Teile:
- **S8a1 Instanz:** `Instance` hält ein `RunShared` über Aufrufe hinweg. `inst.init(fuel)` führt den
  Top-Level-Code aus (07 Top), `inst.call(name, args, fuel)` danach eine Funktion des Einstiegsmoduls als
  ersten Task dieses Aufrufs. Tasks, die er losgelöst startet, bleiben in der Instanz und laufen beim
  nächsten Aufruf weiter. **Nach einer Panik bleibt die Instanz benutzbar** (01 S11): Der Aufruf und seine
  Frames sind weg, Globals und andere Tasks bleiben. Ein `call` vor dem Ende von `init` ist ein Fehler des
  Hosts (eine Lyric-5-Ausnahme, kein Ergebnis). Der CLI-Lauf geht über die Instanz, damit Konformanz und
  Tests die API mitprüfen.
- **S8a2 Laden:** `Vm` mit dem Cache-Verzeichnis des Hosts. `vm.load(name, source, rights)` übersetzt mit
  Cache (01 S10) und prüft die Rechte gegen die Freigabe des Hosts. Ein Fehler wirft `LoadError` mit den
  Diagnosen als Werten. `vm.loadTrusted(bytes, rights)` lädt ohne Übersetzen.
- **S8a3 Werte an der Grenze:** Das Modul trägt eine Tabelle der Exporte, also der öffentlichen
  Top-Level-Funktionen mit den Typen ihrer Parameter und ihres Ergebnisses. Das ändert das Format.
  `Value` ist `Void`, `Int`, `Float`, `Bool`, `Char`, `Str` oder `List` davon. Das `CallResult`
  ist `.Ok(Value)`, `.Error` (Typname, Meldung, Ursachen, Backtrace), `.Panic`, `.Suspended`,
  `.Aborted` oder `.Stale` (01 S11). Eine Funktion mit einem anderen Typ an der Grenze weist der Aufruf
  mit einem Fehler des Hosts ab. Maps und Objekte folgen als Handles mit S8g.

Entschieden nach Empfehlung, mit den Alternativen:
- Der Top-Level-Code läuft über ein **ausdrückliches `init`**, nicht beim Laden: Er kann wie jeder Aufruf
  anhalten (`.Suspended`) und braucht deshalb dieselbe Ergebnisform. Verworfen: `load` führt ihn aus und
  wirft bei einer Panik (zwei Formen für ein Ergebnis), oder der erste `call` führt ihn implizit aus (der
  Host sieht nicht, wessen Budget er zahlt).
- **Losgelöste Tasks gehören der Instanz**, nicht dem Aufruf. Verworfen: sie am Ende des Aufrufs
  abzubrechen; ein Mod, der einen Timer startet, braucht sie über den Aufruf hinaus.

**S8a, Ergebnis (2026-11-12).**
- **S8a1:** `Instance` über einem dauerhaften `RunShared`. `runOn` zerfällt in `newShared`, `callIn` und
  `schedule`. Zwischen zwei Aufrufen werden beendete Tasks und abgearbeitete Einträge der Warteschlange
  vergessen, damit eine langlebige Instanz nicht mit ihren Aufrufen wächst. Die CLI läuft über
  `instanceOf(…).initOutcome`.
- **S8a2:** `Vm` (`src/embed.lyr`) mit `load`, `compile` und `loadTrusted`. Die Übersetzung mit Diagnosen
  als Werten (`compileLoaded`) teilen sich die CLI und der Host; die CLI sagt sie nur noch an. Der Cache nimmt
  einen Ort vom Host (`loadIn`, `storeIn`), und `decode` nimmt mit `null` die Bytes jeder Quelle.
- **S8a3:** Das Modul trägt die Funktionen, die ein Host rufen darf (`Callable`, Format 48): öffentliche
  Funktionen der obersten Ebene des Einstiegs, nicht generisch, nicht die oberste Ebene selbst, mit ihren
  Typen an der Grenze (`Boundary`). `Value` und `CallResult` sind die Formen des Hosts. `init` und `call`
  sind typisiert; ein Aufruf, den die Exporte nicht tragen, wirft `InstanceMisuse`.

Entschieden nach Empfehlung:
- **`exit` im eingebetteten Aufruf** ist ein eigenes Ergebnis `.Exit(code)` und beendet die Instanz.
  Verworfen: als `.Panic` (es ist kein Fehler des Skripts) oder `.Aborted` (das ist die Entscheidung des
  Hosts).
- **Der Name `Callable`**, weil `Export` das Attribut der Prelude verdeckt.

Prüfung:
- 20 neue Tests; insgesamt 402 Tests und 865 Fälle.
- Spec 13 Regeln 1–3, ohne neue Fälle: Die Einbettung erreicht die CLI nicht und wird von den Unit-Tests
  geprüft.
- Zwölf Mutanten: zehn getötet wie vorhergesagt, einer (B4, der Cache wird nie gelesen) überlebt wie
  vorhergesagt als äquivalent. Einer (C3, eine Liste des Hosts mit falscher Slot-Form) überlebte gegen die
  Vorhersage: `for` und `length()` lesen eine Liste ohne `ns`/`nr`. Ein Test, der an eine Liste des Hosts
  anhängt, tötet ihn jetzt.

**S8b, geteilt (2026-11-12).** Gelesen gegen den Code: `runTask` gibt `.Suspended` an sieben Stellen
zurück (Rücksprünge, Aufrufe, ein Native, das sein Budget nicht bekommt), sichert dort aber den Zustand des
Tasks nicht, wie es ein Taskwechsel tut. Ein Native, das sein Budget nicht bekommt, setzt den Rest auf -2,
und der Rest geht verloren (P34). Vier Teile:
- **S8b1 Fortsetzen:** An jeder Stelle, an der `runTask` anhält, sichert es den Zustand wie beim
  Taskwechsel, über eine Funktion statt Code in jedem Arm. Der Scheduler stellt den Task an den Kopf der
  Warteschlange zurück. `inst.resume(budget)` plant weiter. Das Budget wird ein `Budget` statt einer Zahl,
  damit S8b2 die Deadline anfügen kann, ohne die API zu brechen. **P34: Zuteilungen addieren sich.** Was beim
  Anhalten übrig war, bleibt und kommt zu dem dazu, was `resume` gibt. Ein Native, das teurer ist als eine
  Zuteilung, kommt also nach einigen `resume` durch, deterministisch. Verworfen: dem Host sagen, was der
  nächste Schritt braucht (eine zweite Größe an der Grenze, die er ausrechnen muss). Gemessen wird mit der
  `.lyrsasm`-Kontrolle (P47).
- **S8b2 Deadline:** `Budget { fuel, deadline }`. Mit einer Deadline gibt der Scheduler `runTask` das
  Budget in Scheiben und prüft die Uhr zwischen ihnen und vor jedem Native, das abrechnet. `runTask` bleibt
  dabei unverändert, und die Uhr wird nicht an jedem Rücksprung gelesen. Die Deadline ist nicht
  deterministisch (01 S5a). Ein Native prüft sie vor seinem Start, und seine Kostenregel begrenzt, wie weit
  es darüber hinaus läuft.
- **S8b3 Abbruch:** `inst.abort()` nimmt einer Instanz, die ruht oder angehalten ist, alle Tasks. Auch
  geparkte gehen, ohne `defer`. Danach schließt sie die Ressourcen der Instanz: offene Dateien,
  Verzeichnisse, Kindprozesse, Abonnements. Dafür kommt ein Register je Instanz. Die Instanz endet mit
  `.Aborted`. Verworfen: Sie bleibt danach benutzbar. Ihre Ressourcen sind dann geschlossen, und Globals,
  die sie halten, zeigen auf geschlossene Griffe.
- **S8b4 Kostenregeln (P33):** `sort`, `repeat`, `+` und `*` auf Listen und alle anderen schweren Natives
  rechnen vor dem Start ab, je mit Test. `replace` und `split` sind Script-Code (std source-first) und
  zahlen ihr Fuel ohnehin.

**S8b1, Ergebnis (2026-11-13).** Gebaut wie geschnitten: `suspendAt`, das Zurückstellen im Scheduler,
`carry` und `Budget`. Vier neue Tests; die Tests von S8a nehmen `Budget` statt einer Zahl. Vier Mutanten,
alle getötet wie vorhergesagt. 406 Tests, 865 Fälle.

Die `.lyrsasm`-Kontrolle (P47), Release gegen S7k1g:

| Programm | Änderung | erwartet |
|---|---:|---|
| `fib` | −2,3 % | innerhalb ±1 % |
| `loop` | −1,4 % | innerhalb ±1 % |
| `objects` | +2,4 % | innerhalb ±1 % |

Die Vorhersage ist verfehlt: Neun kalte Aufrufe in heißen Armen verschieben die Zuteilung erneut, in beide
Richtungen; im geometrischen Mittel sind es etwa −0,4 %. Die Funktion ist nötig, das Ergebnis wird
angenommen und geht als Datenpunkt in P47 ein.

**S8b2–S8b4, Ergebnis (2026-11-13).**
- **S8b2:** Unter einer Deadline gibt der Scheduler das Fuel in Scheiben zu 10 000 Einheiten
  (`startBudget`, `refill`). Am Ende einer Scheibe liest er die Uhr. `charge` prüft die Deadline vor jedem
  Native, das abrechnet, und merkt sich, was es braucht. Eine Scheibe gibt mindestens das. Ein Warten auf
  Timer oder Natives endet an der Deadline, die Tasks warten weiter. `runTask` bleibt unverändert. Drei
  Mutanten, alle wie vorhergesagt. Ein vierter, ohne jede Deadline, wurde nicht gefahren: Er lässt einen
  Test hängen, statt ihn rot zu machen.
- **S8b3:** `abort` mit einem Register der Dateien, Verzeichnisse und Kinder je Instanz. Was das Skript
  selbst schließt, wird markiert und zwischen zwei Aufrufen vergessen, sonst wüchse das Register mit jedem
  geöffneten File. Kinder bleiben bis zum Ende der Instanz im Register. Drei Mutanten: zwei getötet, einer
  (die Warteschlange bleibt) überlebt wie vorhergesagt als äquivalent, denn die Instanz endet ohnehin.
- **S8b4 (P33):** `costOf` am Anfang von `callNative` rechnet für Text und Sortieren nach Spec 12
  Regel 42 ab. Ein Native, das nicht zahlen kann, tut nichts, und `call.n` hält wie bisher an. Drei
  Mutanten wie vorhergesagt. Die `.lyrsasm`-Kontrolle ist auf 10⁻⁶ gleich mit S8b1:
  Die Abrechnung außerhalb von `runTask` bewegt die Zuteilung nicht.

Spec: 12 Regel 42, 17 Regeln 3–4. 416 Tests, 865 Fälle. **S8b fertig**; P33 und P34 gebaut.

**S8c, Schnitt (2026-11-13).** Gelesen gegen Lyric 5: Die Laufzeit zählt die Allokationen und Bytes je
Thread (`lyr_gc_thread_allocated_bytes`) und setzt eine Prozessgrenze (`lyr_gc_set_heap_limit`, der Weg
von `LyrConfig.heap_limit`).

Entschieden nach Empfehlung:
- **Das Allokationsbudget liest den Zähler der Laufzeit.** `Budget { alloc }` in Bytes. Wie bei der
  Deadline gibt der Scheduler Scheiben, liest den Zähler am Ende jeder Scheibe und vor jedem Native, das
  abrechnet, und hält bei Überschreitung an. `runTask` bleibt unverändert. Ein Aufruf überschreitet
  höchstens um das, was eine Scheibe oder ein einzelnes Native alloziert.
  - **Abweichung von 01 S6** („deterministisch, Zähler im Allokationspfad der VM und der Natives"):
    Gleich ist das Ergebnis, solange der Aufruf nicht auf I/O wartet. Während eines Wartens kann ein
    Task der Laufzeit auf demselben Thread allozieren.
  - Verworfen: ein Zähler an jeder Allokationsstelle der VM. Das wäre Code in den heißen Armen (P47), und
    was ein Native in Lyric 5 alloziert, sähe er trotzdem nicht.
- **Erschöpfung hält an** wie Fuel und Deadline (`.Suspended`). Der Host fragt `inst.haltedBy()` →
  `Halt.Fuel`, `.Deadline` oder `.Memory` und entscheidet dann, ob er mit mehr Budget fortsetzt oder
  abbricht. Verworfen: ein Fehler im Skript (`OutOfMemory`). Das Budget ist eine Grenze des Hosts, nicht
  des Skripts, und dieselbe Form für alle drei Grenzen hält die API klein.
- **Die Prozessgrenze:** `setHeapLimit(bytes)` in `lyric_script.embed`, 0 für keine. Sie gilt für den
  ganzen Prozess, wie in Lyric 5.

**S8c, Ergebnis (2026-11-18).** Gebaut wie geschnitten, mit dem Zähler der Laufzeit, `Halt` und
`setHeapLimit`.
- **Fehler, den der eigene Test fand:** Der erste Treffer setzte den Rest auf 0 zurück. Das nächste Lesen,
  in `refill` gleich nach dem abgewiesenen Native, sah keinen Zuwachs, und der Aufruf lief bis zum Ende
  weiter. Gefunden mit einer Probe am Aufruf; dieselbe Probe bestätigte, dass der Zähler im Haupt- und in
  einem gespawnten Task zählt. Seither führt ein eigenes Flag, ob es eine Grenze gibt, und der Rest bleibt
  negativ, bis `resume` ein neues Budget gibt.
- Vier Tests, vier Mutanten, alle getötet.
- Spec 17 Regel 5. 420 Tests, 865 Fälle.

**S8d, Ergebnis (2026-11-18).**
- **API:** `inst.start(name, args, budget)` und `inst.step(budget?)` geben ein `Step`, `Waiting` oder
  `Done(CallResult)`. Neue Phase `Started`: Sie nimmt nur `step` und `abort`.
- **Umsetzung:** Der Scheduler bekommt eine Weiche `pumping`. Ohne sie kehrt er dort zurück, wo `call`
  warten würde. `runTask` bleibt unberührt.
- **Entschieden nach Empfehlung:** Ein gestarteter Aufruf, den das Budget anhält, läuft mit
  `step(Budget)` weiter, sodass ein Host, der nie blockieren darf, auch kein `resume` braucht. Verworfen:
  ein eigenes `resumeStep` (eine dritte Form für dasselbe).
- **Callbacks aus Natives** (11 Co, „darf nicht warten") kommen mit der Host-API in S8f: Vorher ruft
  kein Native ein Skript.
- **Prüfung:** Fünf Tests, drei Mutanten, alle getötet. Spec 13 Regel 4. 425 Tests, 865 Fälle.

**S8f, geteilt (2026-11-18).** Gelesen gegen den Code: Der Lexer kennt `@` schon als Token, der Parser
keine Attribute. Es gibt kein Modul des Hosts, keine Funktion ohne Rumpf außerhalb von Interfaces und
keinen Aufruf, der aus der VM in Lyric 5 zurückführt, außer über die feste Tabelle der Natives. Drei
Teile:
- **S8f1 Attribute (Art 2):** `@Name` und `@Name(args)` vor jeder Deklaration, die Argumente als
  Konstantenausdrücke (09 At). Das AST trägt sie. Der Checker kennt die geschlossene Liste. In S8 ist
  ihr erstes Glied `@Requires(...)`, die anderen der Liste (P43) kommen mit S11. Ein Name, der nicht
  auf der Liste steht, ist ein Fehler. Die Daten-Attribute (Art 1) mit ihrer Reflexion kommen mit S10.
- **S8f2 Module des Hosts:** `vm.host(name, declarations)` meldet ein Modul an, `import host.<name>`
  löst darauf auf. Ein Modul des Hosts besteht aus Deklarationen ohne Rumpf: Funktionen, Structs und
  Griffe (`class` ohne Felder, die der Host hält). `@Requires(.custom("saves"))` an einer Funktion oder
  am Modul gibt ein Recht des Hosts, das wie `std` beim Laden geprüft wird (01 S2). Der Host gibt es mit
  seinem Namen frei. Die Fehlermenge einer Funktion des Hosts ist ihre Deklaration (P14).
- **S8f3 Implementierungen:** `vm.implement(module, name, fn(Value[]) -> Value)` registriert nach Namen.
  Beim Laden muss jede Deklaration, die das Skript importiert, eine Implementierung haben. Der Aufruf
  aus der VM geht über einen neuen Befehl `call.h` mit der Nummer der Implementierung. Er rechnet wie ein
  Native ab, und `runTask` wird dabei mit der `.lyrsasm`-Kontrolle gemessen (P47). Ein Callback, also
  ein Funktionswert des Skripts, den der Host aufruft, läuft als eigener Aufruf der Instanz. Ein solcher
  Aufruf, den eine Implementierung des Hosts macht, darf nicht warten (11 Co): Er läuft mit `pumping`
  aus, und ein Warten darin ist ein Fehler mit eigenem Code.

**S8e, Ergebnis (2026-11-18).**
- **Gebaut:** Bereiche für `file` und `net` in einer Freigabe (`allowed`, `splitGrant`, `scopesOf`). Die
  Wurzeln der Bereiche von `file` gehen aufgelöst in die Instanz (`fileScopes`). Jede Datei-Native prüft
  ihre Pfade in ihrem Job, bevor sie handelt (`within`): Der Pfad wird aufgelöst (absolut, Links verfolgt,
  ein Pfad, der noch nicht existiert, über seinen nächsten vorhandenen Elternpfad) und Teil für Teil
  verglichen, unter Windows und macOS ohne Groß- und Kleinschreibung. Eine Ablehnung ist `PermissionDenied`
  mit einem eigenen Code, den die Prelude als „outside the scopes this run was given" ausgibt.
- **Entschieden nach Empfehlung:**
  - Eine Ablehnung ist ein `IoError` und kein eigenes `PermissionError`. 01 nennt den Namen, aber 12
    entscheidet einen einzigen Fehler für I/O, und eine Ablehnung des Bereichs ist dasselbe Scheitern wie die
    des Systems. Verworfen: ein zweiter Fehlertyp für dieselbe Lage (Regel 2).
  - Unter Bereichen gibt es keine temporären Dateien oder Verzeichnisse, weil sie außerhalb jedes Bereichs
    liegen.
  - Bereiche binden die Aufrufe des Skripts, nicht die Programme, die es startet (`process`).
- **Die Bereiche von `net`** werden angenommen und gespeichert. Geprüft werden sie mit den Netz-Natives:
  **Uhr S10**.
- **Prüfung:**
  - Sechs Unit-Tests und fünf Konformanzfälle; auf S7 sind vier der fünf Fälle rot, wie vorhergesagt.
  - Vier Mutanten: drei getötet. J2 (ohne `canonicalize`) überlebte gegen die Vorhersage, weil `absolute`
    `..` schon lexikalisch auflöst und nur das Verfolgen von Links ungeprüft war. Ein Test mit einem Link
    nach außen (`ln -s`; wo es das nicht gibt, hat er nichts zu zeigen) tötet ihn jetzt.
  - Spec 17 Regel 6. 431 Tests, 870 Fälle.

**S8f1, Ergebnis (2026-11-19).**
- **Gebaut:** Der Parser liest `@Name` und `@Name(args)` vor einer Deklaration, auf eigener Zeile oder
  davor auf derselben, und hängt sie an Funktion, Typ, Enum oder Interface. Vor allem anderen ist es
  `LYS-PAR0042`. Der Checker prüft die geschlossene Liste vor dem Deklarieren: ein Name zweimal
  (`SEM0068`), ein Argument, das kein Literal und keine Variante ohne Nutzlast ist (`SEM0066`),
  `@Requires` außerhalb eines Moduls des Hosts (`SEM0065`, bis S8f2 also immer), jeder andere Name
  (`SEM0011`).
- **Entschieden nach Empfehlung:** Ein Attribut, das nicht auf der Liste steht, ist ein Fehler und keine
  Warnung, weil eine geschlossene Liste, die Unbekanntes duldet, keine ist (09 At). Verworfen: ignorieren
  wie Python-Dekoratoren ohne Wirkung.
- **Prüfung:** Fünf Konformanzfälle (Spec 11 Regel 1), auf S7 alle fünf rot. Drei Mutanten, alle getötet,
  aber nur durch die Konformanz, die Unit-Tests sehen keinen. 431 Tests, 875 Fälle.

**S8f2, Zuschnitt (2026-11-19).** Gelesen gegen den Code. Ein Aufruf des Hosts braucht keinen eigenen
Befehl, er geht über `call.n` mit einem neuen Native `host`. Jede Funktion des Hosts wird im Modul eine
Funktion aus drei Befehlen: Nummer laden, `call.n host`, zurückgeben. Die Nummer steht im Slot hinter den
Parametern. Damit bleibt `runTask` unberührt, und die Kontrolle nach P47 betrifft nur `callNative`, wie in
S8b4. Neu geteilt:
- **S8f2 Funktionen des Hosts:**
  - `vm.host(name, source)` meldet ein Modul an. Es wird beim Anmelden geprüft, und ein Fehler darin ist
    ein `LoadError` des Hosts. `import host.<name>` löst darauf auf, und ohne Anmeldung ist es
    `LYS-RES0003`. Die Kommandozeile meldet keines an.
  - Ein Modul des Hosts hält nur Funktionen ohne Rumpf, deren Parameter und Ergebnis Werte der Grenze
    sind (S8a3), und `@Requires("recht")` an ihnen (`LYS-SEM0930`, `LYS-SEM0931`).
  - Ein Import verlangt die Rechte dessen, was er nennt. Ein Import des ganzen Moduls verlangt alle.
    Geprüft wird beim Laden wie bei `std` (01 S2). Der Name eines Rechts ist frei. Heißt er wie eine Klasse
    von `std`, ist er diese Klasse (ein Mechanismus).
  - `vm.implement(module, name, fn(Value[]) -> Value throws HostFailure)` registriert eine
    Implementierung. Beim Laden muss jede Funktion des Hosts, die das Programm erreicht, eine haben, sonst
    ist es ein `LoadError`.
  - Ein `HostFailure` ist für das Skript eine Panik mit eigenem Code (`LYS-RT0900`). Was ein Host
    deklariert werfen lässt, kommt mit S8f3.
- **S8f3 Griffe, Fehler, Callbacks:**
  - Griffe sind `class` ohne Felder, ihre Methoden ohne Rumpf, und an der Grenze `Value.Handle`.
  - Die Fehlermenge einer Funktion des Hosts ist ihre Deklaration (P14). Ein `HostFailure` mit einem
    deklarierten Typ wird geworfen.
  - Callbacks dürfen nicht warten (11 Co).
- **Structs an der Grenze** kommen mit der tiefen Kopie (S8g).
- **Entschieden nach Empfehlung:**
  - Das Recht steht als String: `@Requires("saves")` statt `.custom("saves")` aus 01 S2. Die
    Argumentregel von 09 nimmt nur Literale und Varianten ohne Nutzlast, und eine eigene Variante mit
    Nutzlast nur für `@Requires` wäre ein zweiter Begriff von Konstante.
  - Ein Recht steht an der einzelnen Deklaration. „Ein ganzes Modul" heißt: jede Deklaration trägt es.
    Verworfen: eine Form am Modul. Sie wäre eine zweite Schreibweise derselben Sache, und Script hat keine
    Modul-Attribute.
  - Rechte gelten je Import und nicht je Aufruf, wie bei `std`.

**S8f2, Ergebnis (2026-11-19).** Gebaut wie geschnitten.
- **Gebaut:**
  - `vm.host` übersetzt beim Anmelden ein Probeprogramm `import host.<name>`. Ein Fehler darin ist ein
    `LoadError` mit den Befunden, und der Name bleibt frei.
  - Der Loader führt die Module des Hosts als eigenes Paket (`hostPackage`). Der Parser nimmt dort
    Funktionen ohne Rumpf.
  - Die Rechte eines Imports zählt der Loader aus den `@Requires` der genannten Funktionen.
  - Jede Funktion des Hosts wird ein Stummel aus drei Befehlen über das Native `host` (Nummer 156).
    `callNative` hat dafür einen Arm mehr, `runTask` ist unberührt.
  - Das Modul trägt die Tabelle seiner Funktionen des Hosts (Format 49). `loadTrusted` prüft sie gegen
    die Implementierungen wie `load`.
- **Prüfung:**
  - Zehn Unit-Tests und ein Konformanzfall (Spec 13 Regel 5: Die Kommandozeile meldet kein Modul an). Der
    Fall ist auf S7 rot, über seinen Text.
  - Fünf Mutanten, alle getötet, aber nur durch die Unit-Tests: Die Kommandozeile hat keinen Host. L2 (jeder
    Import verlangt jedes Recht) tötete fünf Tests statt des einen vorhergesagten.
  - Kontrolle nach P47: Die Befehlszahlen von `fib`, `loop` und `objects` im Release-Build weichen
    höchstens um 5e-6 von S8b4 ab. Der neue Arm von `callNative` verschiebt `runTask` nicht.
  - 441 Tests, 876 Fälle.

**S8f3, Zuschnitt (2026-11-19).** Gelesen gegen den Code. Die std hält Objekte des Systems als Klasse mit
einem Feld `handle: Any` (`File` über `ScriptFile`). Typen, deren Werte die VM ohne Deskriptor hält
(`vmHeld`: `Task`, `Channel` …), gibt es schon, und ihre Methoden sind gewöhnliche Funktionen. Drei Teile:
- **S8f3a Griffe:**
  - Ein Modul des Hosts darf `class Name { … }` deklarieren: ohne Felder, Typparameter, Konformanzen und
    Konstanten, mit Methoden ohne Rumpf, auch `static`. Die Klasse ist `vmHeld`, ihr Wert ein Objekt
    `HostHandle` der VM mit dem Namen der Klasse und einer Nummer.
  - An der Grenze ist sie `Boundary.Handle("game.Sprite")` und `Value.Handle(Handle { type, id })` (Format
    50). Die Nummer gehört dem Host, der die Tabelle seiner Objekte führt. Eine Methode heißt beim
    Implementieren `"Sprite.move"`, und ihr Empfänger ist das erste Argument.
  - Das Skript baut keinen Griff: `Sprite { }` ist `LYS-SEM0932`. `==` auf Griffen ist `LYS-SEM0059` wie
    bei jeder Klasse ohne `Identity` und `Equatable`.
  - **Attribute vor Methoden.** S8f1 las Attribute nur vor Deklarationen der obersten Ebene. Vor einer
    Methode war ein `@` ein Syntaxfehler, obwohl 09 At Attribute an allen Deklarationen erlaubt. Der Parser
    nimmt sie jetzt vor jeder Methode und jedem Interface-Mitglied, und vor einem Feld sind sie
    `LYS-PAR0042`. `@Requires` an einer Methode eines Griffs gibt ein Recht. Ein Import, der den Griff
    nennt, verlangt die Rechte seiner Methoden.
- **S8f3b Structs und Fehler:**
  - Ein Modul des Hosts darf Structs mit Feldern der Grenze deklarieren. Sie gehen als Kopie über die
    Grenze (`Value.Struct`).
  - Ein Fehler des Hosts ist ein solcher Struct mit `:: [Error]`. Eine Funktion des Hosts darf mit ihnen
    `throws` schreiben, und ihre Menge ist die Deklaration (P14). Ein `HostFailure`, der einen solchen Wert
    trägt, wird im Skript geworfen.
  - Woher `message()` eines solchen Structs kommt, entscheidet sein Zuschnitt.
- **S8f3c Callbacks:**
  - Ein Funktionstyp darf Parameter einer Funktion des Hosts sein. Der Host bekommt einen Wert, den er
    über die Instanz aufruft: während seine Implementierung läuft, oder später als eigenen Aufruf.
  - Ein Callback darf nicht warten (11 Co). Er läuft mit `pumping` aus, und ein Warten darin ist ein Fehler
    mit eigenem Code. Nach einem Reload ist er `.Stale` (01 S7c).
- **Entschieden nach Empfehlung:**
  - Ein Griff ist eine Nummer des Hosts und kein Lyric-5-Objekt in `Value`. Lyric 5 hat keinen gemeinsamen
    Typ für die Objekte eines Hosts, und über die C-ABI (S8h) geht ohnehin nur eine Zahl, wie Luas light
    userdata. Verworfen: ein Interface `HostObject`, das jeder Typ des Hosts erfüllen müsste.
  - Ein Griff hat kein `==`. Was zwei Griffe gleich macht, weiß der Host, und er kann es als Methode
    geben. Verworfen wurden zwei Wege. Griffe je Nummer in der Instanz zu internieren, hielte jeden Griff
    bis zum Ende der Instanz. Ein Vergleich nach Nummer wäre ein zweiter Begriff von Gleichheit neben
    `Identity` und `Equatable`.
  - Ein Griff sagt dem Host nicht, wann das Skript ihn fallen lässt, denn Script hat keine Finalizer. Der
    Host räumt seine Tabelle selbst, etwa je Instanz.
  - Structs an der Grenze kommen mit den Fehlern in S8f3b und nicht erst in S8g, weil ein Fehler des Hosts
    ohne sie nichts tragen kann. S8g behält die Isolation zwischen Instanzen.

**S8f3a, Ergebnis (2026-11-23).** Gebaut wie geschnitten.
- **Gebaut:**
  - Eine Klasse eines Moduls des Hosts ist beim Deklarieren `vmHeld` und trägt den Namen ihres Moduls.
    Ihre Methoden werden Stummel wie die Funktionen des Hosts, mit dem Empfänger als erstem Parameter
    der Tabelle.
  - Die VM hält einen Griff als `HostHandle`. `refOf` und `valueOfRef` kopieren ihn über die Grenze
    wie einen String.
  - Der Loader zählt die `@Requires` der Methoden, wenn ein Import die Klasse nennt.
- **Lyric-5-Fehler:** Ein `if` mit einem bloßen `null`-Zweig als Wert eines Match-Arms unter einem
  optionalen `let` ließ den Compiler abstürzen (`LYR-ICE0001`, lyric#740). Umgangen in
  `Checker.hostItem`, indem der Arm früh verlassen wird.
- **Prüfung:**
  - Acht Unit-Tests und zwei Konformanzfälle (Spec 11 Regel 1, Spec 13 Regel 6). Beide Fälle sind auf
    S8f2 rot.
  - Sechs Mutanten, alle getötet, M5 (Methoden verlieren ihre Attribute) auch durch einen Fall. Gegen die
    Vorhersage tötete M1 (`boundaryOf` vergisst Griffe) den Test der fremden Klasse nicht. Mit `Other`
    scheitert auch die richtige Klasse an `fits`, und die Meldung lautet gleich.
  - 449 Tests, 878 Fälle; Format 50.

**S8f3b, Ergebnis (2026-11-23).** Gebaut wie geschnitten. Den offenen Punkt des Zuschnitts, woher
`message()` kommt, entscheidet die Regel der Griffe.
- **Gebaut:**
  - Ein Struct eines Moduls des Hosts trägt den Namen seines Moduls. Seine Felder müssen Werte der Grenze
    sein, ohne Vorgaben, und `Error` ist seine einzige mögliche Konformanz (`LYS-SEM0930`).
  - An der Grenze ist er `Boundary.Struct("store.Pos")` und `Value.Struct(StructValue { type, fields })`,
    die Felder in der Reihenfolge der Deklaration. Das Modul trägt eine Tabelle dieser Structs mit
    Deskriptor und Feldern (Format 51). Die Umwandlungen legen jedes Feld dorthin, wo der Deskriptor es
    nach Namen führt.
  - Eine Funktion des Hosts darf `throws` mit Fehlern des Hosts schreiben. Jede andere Menge, auch die
    nackte Form, ist `LYS-SEM0930`.
  - `HostFailure` trägt optional einen Fehler. Passt er zu einem deklarierten Typ, legt das Native ihn
    in das Register eines Referenzergebnisses und setzt ein Flag hinter der Nummer. Der Stummel prüft das
    Flag mit `jump.if.not` und wirft mit dem vorhandenen `throw`. Ein undeklarierter Fehler ist
    `LYS-RT0900`. `runTask` ist unberührt, `callNative` unverändert.
- **Entschieden nach Empfehlung:**
  - Jede Methode eines Typs des Hosts ist die des Hosts, auch `message()` eines Fehlers. Der Host
    implementiert `"SaveError.message"` und bekommt den Fehler als Kopie. Verworfen wurden drei Wege.
    Rümpfe in Modulen des Hosts brächen die Regel „nur Deklarationen". Eine Nachricht aus einem Feld
    mit festem Namen wäre stille Magie. Ein eigenes Feld in `HostFailure` trennte die Nachricht vom Wert,
    den das Skript fängt.
  - Felder haben keine Vorgaben. Eine Vorgabe ist ein Ausdruck, und ein Modul des Hosts hält keinen
    Code. Ein Skript, das einen solchen Struct baut, nennt jedes Feld.
  - Die Felder an der Grenze stehen in der Reihenfolge der Deklaration, nicht nach Namen. So liest es
    sich wie ein Tupel, und die C-ABI (S8h) gibt sie ebenso.
- **Prüfung:**
  - Fünf Unit-Tests: Kopie hin und zurück, geworfen und gefangen, nicht gefangen als `.Error` beim Host,
    undeklariert als Panik, über Bytecode.
  - Ein Test aus S8f2 erwartete `SEM0930` für einen Struct. Die Regel fiel mit diesem Slice, der Test
    prüft jetzt ein Enum.
  - Kein Konformanzfall, weil die Kommandozeile keinen Host hat. 454 Tests, 878 Fälle.
  - Sieben Mutanten, alle getötet: Fehler als Panik, Stummel ohne Wurf, Felder vertauscht, Felder
    ungeprüft, jede `throws`-Menge erlaubt, jede Konformanz erlaubt, Bytecode ohne `throws`. Die
    Kontrolle aus S8f3a tötet nur ihren Test.

**S8f3c, Zuschnitt (2026-11-23).** Gelesen gegen den Code. Eine Implementierung des Hosts ist
`fn(Value[]) -> Value` und hängt an der `Vm`, die viele Instanzen teilen. Sie weiß nicht, welche Instanz
sie ruft. Ein Funktionswert des Skripts ist ein `ScriptObject` mit der Nummer seiner Funktion in
`scalars[0]`, und ein Aufruf über ihn legt das Objekt nach `r[0]` des Gerufenen. `hostCall` läuft im
Lyric-5-Task der VM, mitten in `runTask`, auf 256 KiB Stack. Während eines Aufrufs bleibt die Instanz in
`Ready`, und ein `call` aus einer Implementierung heraus würde die laufende Warteschlange zerlegen.
- **Gebaut wird:**
  - Ein Funktionstyp, dessen Parameter und Ergebnis Werte der Grenze sind, darf Parameter einer Funktion
    des Hosts sein. Das gilt nur dort und nur auf oberster Ebene. Als Ergebnis, in einer Liste, in einem
    Feld oder an einer Funktion, die der Host ruft, ist er `LYS-SEM0930`. An der Grenze ist er
    `Boundary.Fn(params, result)`. Der Wert für den Host ist `Value.Callback(Callback { instance, id })`,
    ein Eintrag in einer Tabelle der Instanz und kein Verweis in ihren Heap (01 S9).
  - Eine Implementierung bekommt als erstes Argument ihren **`Caller`**, den Aufruf der Instanz, der sie
    ruft. `vm.implement(module, name, fn(Caller, Value[]) -> Value throws HostFailure)`.
  - **Während die Implementierung läuft:** `caller.invoke(cb, args)` ruft den Callback als eigenen Task
    auf einem eigenen Lyric-5-Task bis zu seinem Ende. Sonst läuft nichts in der Instanz. Er zahlt aus
    dem Budget des Aufrufs, in dem er steht. Wartet er, hält ihn das Budget an oder ruft er `exit`, ist
    sein Ergebnis eine Panik `LYS-RT0901`, und die Instanz bleibt bedienbar. Callbacks, die sich über
    Funktionen des Hosts gegenseitig rufen, enden bei 64 Ebenen mit `LYS-RT0006`.
  - **Danach:** Ein Callback gilt, solange die Implementierung läuft, der er übergeben wurde.
    `caller.keep(cb)` behält ihn, bis `inst.release(cb)` ihn freigibt oder die Instanz endet.
    `inst.invoke(cb, args, budget)` ruft einen behaltenen Callback wie `call`: Er darf warten, und das
    Budget hält ihn an, mit `resume`. Ein nicht behaltener, freigegebener oder fremder Callback und ein
    `Caller` nach dem Ende seiner Implementierung sind ein `InstanceMisuse`.
  - Eine neue Phase **`Running`** gilt, solange ein Aufruf der Instanz läuft. `call`, `start`, `init`,
    `resume` und `inst.invoke` aus einer Implementierung heraus sind darin ein `InstanceMisuse`.
  - Format 52 für `Boundary.Fn`.
- **Entschieden nach Empfehlung:**
  - **Der `Caller` als Argument.** Der Host muss wissen, welche Instanz ihn ruft, um in sie
    zurückzurufen. Verworfen wurden drei Wege. Eine „aktuelle Instanz" je Thread wäre stille Magie. Ein
    Verweis auf die Instanz im `Value` bräche die Regel „eine Kopie, nie ein Verweis" (01 S9). Eine
    zweite Form von `implement` mit Kontext wäre ein zweiter Mechanismus für dasselbe.
  - **Geliehen, behalten mit `keep`** (JNIs lokale und globale Referenzen). Der häufige Fall, ein
    Vergleicher oder ein `forEach`, räumt sich selbst. Verworfen: jeden Callback zu behalten, bis der
    Host ihn freigibt (Luas `luaL_ref`). Ein vergessenes `release` je Bild eines Spiels wüchse ohne Ende.
  - **Das Budget des Aufrufs** gilt für einen Callback während der Implementierung. Sonst entkäme eine
    Schleife über einen Callback dem Budget des Sandkastens. Verworfen: ein eigenes Budget je
    verschachteltem Aufruf. Halten könnte es nicht, denn unter dem Callback steht die Implementierung
    auf dem Stack. Ein Callback danach ist ein eigener Aufruf mit eigenem Budget, wie `call`
    (11 „Budget je Aufruf").
  - **Kein `.Stale` hier.** `.Stale` hängt am Reload, und der kommt mit S9 (Plan-Zeile S9: `Stale`).
    Die Tabelle der Instanz ist die Stelle, an der S9 alte Callbacks verwirft.
  - **Ein nicht wartender Start eines Callbacks** (`start` für einen Callback, für das `onTick` eines
    Spiels) kommt nicht mit diesem Slice. **Uhr:** der Beispiel-Host des Spiels im Abschluss von S8.
- **Prüfung:** Unit-Tests für Aufruf während und nach der Implementierung, `keep` und `release`,
  Warten, Budget und `exit` im Callback (`RT0901`), Tiefe (`RT0006`), Fehler und Panik des Callbacks
  als Ergebnis, fremde Instanz, `Running`, Checker-Regeln und Bytecode. Mutanten mit Vorhersage. P47:
  `runTask` und `callNative` bleiben unberührt, deshalb keine `.lyrsasm`-Kontrolle, es sei denn, der Diff
  berührt sie doch.

**S8f3c, Ergebnis (2026-11-23).** Gebaut wie geschnitten.
- **Gebaut:**
  - `Boundary.Fn(FnBoundary { params, result })` steht nur an Parametern einer Funktion des Hosts
    (Format 52). Der Checker nimmt einen Funktionstyp dort, wenn seine Parameter und sein Ergebnis die
    Grenze kreuzen; sonst bleibt er `LYS-SEM0930`.
  - `hostCall` trägt jeden Callback als geliehenen Eintrag in die Tabelle der Instanz ein und übergibt
    `Value.Callback { instance, id }`. Die Nummer der Instanz zählt je Prozess hoch, damit ein Callback
    einer anderen Instanz nie passt. Am Ende der Implementierung, ob sie wirft oder nicht, endet der
    `Caller`, und die nicht behaltenen Einträge gehen.
  - `caller.invoke` baut den Task wie ein Aufruf über einen Funktionswert (Objekt in `r[0]`) und lässt
    ihn auf einem eigenen Lyric-5-Task laufen. Ein Task, der warten würde, wird aus jedem Warteort
    genommen (`unpark`, jetzt auch von `cancelTask` benutzt) und als Waise markiert; der Scheduler
    überspringt Waisen. Hält das Budget an, wird es auf 0 gesetzt, nicht auf −2: sonst wiederholte das
    `resume` die Funktion des Hosts (P34). Nach `exit` gilt das Budget von vorher wieder.
  - `inst.invoke` und `inst.release` an der Instanz, die Phase `Running` in `resume`, `step` und dem
    Eintritt eines Aufrufs.
  - Fehler eines Callbacks sind sein Ergebnis `.Error`, eine Panik `.Panic`; die Implementierung
    entscheidet, was sie daraus macht.
- **Prüfung:**
  - Zehn Unit-Tests in `tests/callbacks.lyr`. Kein Konformanzfall, weil die Kommandozeile keinen Host
    hat. 464 Tests, 878 Fälle.
  - Zwölf Mutanten mit Vorhersage, alle getötet, jeder vom vorhergesagten Test: ohne Waisen-Sprung, ohne
    `unpark`, Budget bleibt −2, Budget nach `exit` nicht zurück, ohne Tiefengrenze, geliehene bleiben,
    `Caller` bleibt aktiv, ohne `Running`, ohne Instanzprüfung, jeder Funktionstyp erlaubt, Bytecode ohne
    Ergebnis, falsche Instanznummer. Die Kontrolle aus S8f3a tötet nur ihren Test.
  - Der Mutant ohne `unpark` überlebte den ersten Testsatz: nur ein Timer blieb liegen. Der Test mit
    einem Kanal kam deshalb dazu.
  - Lyric-5-Fehler lyric#744: `(_, _) =>` ist ein ICE; die Tests schreiben `(_, _args)`.
- **Uhr bleibt:** der nicht wartende Start eines Callbacks, im Beispiel-Host des Spiels beim Abschluss
  von S8.

**S8g, Zuschnitt (2026-11-23).** Gelesen gegen den Code.
- Kein Wert der API hält einen Verweis in den Heap einer Instanz. `Value` ist eine Kopie, ein Griff ist
  eine Nummer des Hosts, und ein Callback trägt die Nummer seiner Instanz, die geprüft wird. Das Eigentum
  je Instanz (01 S9) folgt also aus den Typen der API. Das Feld `owner` an jedem Objekt wurde nie gesetzt.
- Die Maps von Script hashen über `DefaultHasher`, unter dem Schlüssel des Prozesses (`hash.mixInt`,
  `hash.mixStr`). Lyric 5 hat daneben nur `FixedHasher`, unter dem Nullschlüssel. Zeit und Zufall aus
  dem System gehören schon zum Recht `os`.
- S8a3 hat Maps an der Grenze auf S8g verschoben, „als Handles". S8f3 hat Griffe danach als Nummern des
  Hosts entschieden. Für die Maps fehlt also eine Entscheidung, und die Zeile S8a nennt sie.
- Gemeinsamer veränderlicher Zustand über Instanzen hinweg:
  - der Zähler `serials`, ein gewöhnliches Feld;
  - `vm.impls`, das `implement` auch nach dem ersten `load` ändert;
  - die Teildatei des Caches, `<pfad>.<pid>.tmp`, in die zwei Threads eines Prozesses gleichzeitig
    schreiben würden.
- Eine Instanz mit einem wartenden Native hält einen Lyric-5-Task auf dem Thread, der ihn startete.
  Lyric 5 bewegt keinen Task zwischen Threads und gibt keine Kennung des Threads heraus.

Drei Teile:
- **S8g1 Seed und Eigentum:**
  - `vm.load(…, seed: ?int = null)` und ebenso `loadTrusted`. Mit einem Seed mischt die Instanz jeden
    Hash unter `FixedHasher`, mit dem Seed als erstem Wort. Ohne Seed bleibt es beim Schlüssel des
    Prozesses.
  - `owner` fällt weg. Spec 13 sagt in einer Regel, was zwischen Instanzen geht: Werte der API, also
    Kopien, Griffe des Hosts und Callbacks nur in ihrer eigenen Instanz.
  - Prüfung: gleicher Seed in zwei Instanzen gibt dieselben Hashes; ein anderer Seed andere. Ein Wert,
    den eine Instanz gibt und eine andere bekommt, ist eine Kopie: Eine Änderung in der zweiten sieht die
    erste nicht.
- **S8g2 Maps an der Grenze:**
  - `Map<K, V>` mit Schlüsseln aus `int`, `char`, `bool` und `string` und Werten der Grenze geht als
    tiefe Kopie über die Grenze: `Boundary.Map`, `Value.Map(MapValue { keys, values })`, in der
    Reihenfolge der Map (Format 53).
  - Der Host baut sie mit den Hashes, die das Skript selbst rechnen würde, unter dem Schlüssel der
    Instanz. Ein Schlüssel, der zweimal vorkommt, ist ein `InstanceMisuse`.
  - `Set` und andere Klassen des Skripts gehen nicht über die Grenze.
  - Prüfung: hin und zurück, Nachschlagen im Skript nach dem Bau durch den Host (mit und ohne Seed),
    Reihenfolge mit einem Dutzend Schlüsseln, doppelter Schlüssel, Bytecode.
- **S8g3 Threads:**
  - `serials` wird ein `Atomic<int>`.
  - Jede Instanz trägt eine Sperre aus einem `Atomic<int>`. Jeder Eintritt nimmt sie mit
    `compareAndSet`: `init`, `call`, `start`, `step`, `resume`, `invoke`, `abort` und `release`. Findet
    ein Eintritt sie genommen, ist das ein `InstanceMisuse` („the instance is running a call"), ob vom
    selben Thread aus einer Implementierung oder von einem anderen.
  - `inst.resting()` ist wahr, wenn kein Aufruf läuft und kein Native wartet. Nur dann darf der Host die
    Instanz auf einen anderen Thread geben (11 Thr).
  - Die `Vm` ist nach dem ersten `load` versiegelt: `host` und `implement` sind danach ein
    `HostMisuse`. So teilen Threads sie nur lesend.
  - Die Teildatei des Caches trägt neben der pid eine Nummer aus einem `Atomic`.
  - Prüfung:
    - zwei Instanzen auf zwei Threads (`Thread.spawn`) gleichzeitig, mit richtigem Ergebnis;
    - eine ruhende Instanz, die nacheinander auf zwei Threads gerufen wird;
    - ein zweiter Eintritt, während eine Implementierung des Hosts auf einen Kanal wartet: Misuse,
      danach geht die Instanz weiter;
    - `implement` nach `load`;
    - zwei Threads, die dieselbe Quelle mit Cache laden.
- **Entschieden nach Empfehlung:**
  - **Eigentum aus den Typen, kein Feld.** Verworfen: `owner` setzen und an der Grenze prüfen. Kein
    Verweis kreuzt die Grenze, also gäbe es nichts zu prüfen, und jedes Objekt zahlte 8 Byte
    (Messpunkt 4). Erlang trennt Prozesse ebenso über Kopien, ohne Etikett am Objekt.
  - **Der Seed als Präfix unter `FixedHasher`.** Ein geheimer Seed macht den Zustand nach dem ersten
    Wort geheim, also bleibt der Schutz vor HashDoS. Verworfen: ein Hasher mit freiem Schlüssel in
    Lyric 5s std.hash, denn das wäre eine Änderung an Lyric 5 und hielte S8 an. Bietet Lyric 5 ihn
    später, ist der Tausch lokal.
  - **Der Seed beim Laden, nicht an der Instanz.** `init` hasht schon, also muss er vor dem
    Top-Level-Code feststehen. Ein Parameter wie `allow` kann nicht zu spät kommen. Verworfen:
    `inst.seed(n)` vor `init`, eine Phase mehr für eine Zahl.
  - **Maps als Kopie mit den Hashes des Skripts.** Verworfen: Maps als Griffe. Ein Griff ist seit S8f3
    eine Nummer des Hosts, und ein Verweis in den Heap bräche 01 S9. Ebenfalls verworfen: den Index
    beim ersten Zugriff im Skript bauen. Dann prüfte jeder Zugriff jeder Map ein Flag. Die Formeln der
    vier Schlüsseltypen nachzubilden ist klein, und das Nachschlagen nach dem Bau prüft sie.
  - **Eine Sperre je Instanz, die Bewegung über `resting`.** Lyric 5 gibt keine Kennung des Threads
    heraus. Prüfen lässt sich deshalb der gleichzeitige Eintritt, nicht der Wechsel mit wartendem
    Native. V8 trennt dasselbe: ein `Locker` für den Eintritt, und ein Isolate wechselt den Thread nur
    ohne laufende Arbeit. Verworfen: jede Instanz threadsicher machen (11 Thr C). Das hieße Locks in
    jedem Befehl, gegen 07.
  - **Die `Vm` versiegelt.** Verworfen: ein Lock um `impls`. Eine Implementierung, die nach dem Laden
    käme, würde ohnehin nicht geprüft, denn `load` prüft jede Funktion gegen die Implementierungen.
  - **Objekte des Skripts beim Host:** Neben den behaltenen Callbacks gibt es in 1.0 keine. Die
    „Host-Referenzen" in 01 S7a sind damit die Callbacks, und die werden beim Reload `.Stale`.

**S8g1, Ergebnis (2026-11-23).** Gebaut wie geschnitten.
- **Gebaut:**
  - `seed` an `load` und `loadTrusted` steht im `RunShared` der Instanz. `hash.mixInt` und `hash.mixStr`
    gehen über `mixWord` und `mixText`, die mit einem Seed unter `FixedHasher` mischen, den Seed als
    erstes Wort, und ohne Seed unter `DefaultHasher`.
  - `owner` ist weg. Spec 13 Regel 9 sagt, was zwischen Instanzen geht.
- **Nicht versprochen:** Die Spec verspricht nur die Hashes mit Seed, nicht den Determinismus eines Laufs
  ohne Rechte. `sleep` steht ohne Recht im Prelude und hängt an der Wanduhr (P70, Uhr: Abschluss von S8).
- **Prüfung:**
  - Drei Unit-Tests in `tests/isolation.lyr`. Der erwartete Hash wird im Test mit Lyric 5s `FixedHasher`
    nachgerechnet, nicht nur zwischen zwei Instanzen verglichen. 467 Tests.
  - Drei Mutanten, alle vom vorhergesagten Test getötet: Seed nicht gesetzt, Seed nicht gemischt,
    `loadTrusted` ohne Seed. Die Kontrolle aus S8f3a tötet nur ihren Test.

**S8g2, Ergebnis (2026-11-23).** Gebaut wie geschnitten.
- **Gebaut:**
  - Der Checker lässt `Map<K, V>` an die Grenze, wenn `K` aus `int`, `char`, `bool`, `string` ist und `V`
    selbst die Grenze kreuzt. Der Codegen schreibt je solcher Instanz eine Zeile `MapDesc` (Grenze und
    Typbeschreibung) in die neue Tabelle `maps` des Moduls; Format 53.
  - `refOf` baut eine Map des Hosts als Objekt der Klasse `Map` aus std.collections: Schlüssel, Werte,
    Hashes, Lebend-Bits und den Index, die Hashes über dieselben `mixWord`/`mixText` wie das Skript und
    unter dem Seed der Instanz. `valueOfRef` gibt nur die lebenden Einträge in ihrer Reihenfolge zurück.
  - `fits` prüft eine Map des Hosts: gleich viele Schlüssel und Werte, passende Typen, kein Schlüssel
    zweimal; sonst `InstanceMisuse` wie bei jedem anderen Argument.
- **Eine Regel fiel:** Drei alte Pins nahmen `Map<int, int>` als Typ, der die Grenze nicht kreuzt. Sie
  stehen jetzt auf `Map<(int, int), int>`, das weiter nicht kreuzt.
- **Prüfung:**
  - Fünf Unit-Tests in `tests/boundarymaps.lyr`, darunter ein Fund jedes Schlüssels einer Map des Hosts
    mit und ohne Seed, und eine Map, die das Skript weiterbaut. 472 Tests, 878 Konformanzfälle.
  - Acht Mutanten, alle getötet. Drei töteten mehr als vorhergesagt, weil die Vorhersage nur den
    gemeinten Test las, nicht jeden, der die Funktion ruft.

**S8g3, Ergebnis (2026-11-23).** Gebaut wie geschnitten, mit drei Abweichungen.
- **Gebaut:**
  - `Instance` trägt `busy: Atomic<bool>`. `init`, `call`, `start`, `step`, `resume`, `invoke`,
    `release` und `abort` nehmen es mit `compareAndSet` und geben es mit einem `defer` zurück.
  - `inst.resting()` ist wahr, wenn kein Eintritt läuft, kein Native wartet und kein Abo auf Signale
    offen ist.
  - `serials` ist ein `Atomic<int>`. Die Teildatei des Caches heißt `<pfad>.<pid>.<n>.tmp`, `n` aus einem
    `Atomic` des Prozesses.
  - Die `Vm` trägt `sealed: Atomic<bool>`. `load`, `loadTrusted` und `compile` setzen es.
- **Abweichungen vom Zuschnitt:**
  - Die Meldung einer zweiten Entry hat die Form der Phasenmeldungen („a call on an instance that is
    running a call"), nicht „the instance is running a call". So bleiben die Pins aus S8f3c gültig, und
    der Host liest eine Form.
  - `host` nach dem Siegel ist ein `LoadError` mit Grund, nicht ein `HostMisuse`: `host` wirft schon
    heute `LoadError` für jeden Fehler des Hosts (auch „registered already"), und eine zweite Fehlerart
    bräche jeden Aufrufer.
  - Auch `compile` und ein gescheiterter `load` siegeln. Jeder Load liest, was registriert ist; ein
    Siegel, das am Ergebnis hängt, wäre eine zweite Regel. Ein alter Test implementierte nach einem
    gescheiterten Load, er nimmt jetzt eine frische `Vm`.
- **Prüfung:**
  - Sechs Unit-Tests in `tests/threads.lyr`. 478 Tests, 878 Konformanzfälle.
  - Sieben Mutanten. Ohne Sperre (T1) fällt neben `aSecondEntryWaits` auch der Renntest
    `entriesFromTwoThreadsTakeTurns`: zwei Threads rufen je 300 Mal, ein genommener Aufruf ging verloren.
    Das ist ein Lauf, kein Beweis, dass er das Rennen immer fängt.
  - Zwei Mutanten überleben, wie vorhergesagt: die Teildatei des Caches ohne eigene Nummer (vier Threads
    laden dieselbe Quelle, und das Rennen traf nicht) und die Seriennummer ohne atomares Inkrement. Beide
    Rennen sind ungetestet.

**S8h, Zuschnitt (2026-11-23).** Gelesen gegen Lyric 5s `@Export` (Spec 13 ABI am Pin, `TypeChecker`
`CheckExport`, `std.ffi`, `examples/embedded-host`):
- Ein Export nimmt und gibt nur Skalare, `bool`, `char`, `Ptr<T>`, `CStr`, `@Layout(C)`-Structs und
  -Enums und C-Funktionszeiger. Kein `string`, keine Klasse, kein Array, kein Lyric-`fn`.
- Ein Export mit `throws` gibt `LyrStatus` und schreibt sein Ergebnis in einen Zeiger; der Fehler (Typ,
  Meldung, Ursache) liegt je Thread für `lyr_take_error`. Eine Panik in einem Export **ohne** `throws`
  beendet den Prozess.
- Ein Objekt lebt über Aufrufe aus C nur als `GcHandle<T>` einer Klasse; der GC bewegt nicht.
- Die Probe (Paket außerhalb des Repos) bestätigt: `Ptr<CStr>` wird `const char **`, ein
  `@Layout(C)`-Struct geht als Wert, ein Parameter `extern "C" fn(...)` wird ein typisierter
  Funktionszeiger, den Lyric aufruft, und ein geworfener Fehler kommt als `LYR_ERROR` mit Typ und
  Meldung an.
- `lyr_init` muss vor dem ersten Export laufen. Fremde Threads hängen sich beim ersten Export an.
- `lyric5 build --lib` baut `liblyric_script.a` (oder mit `--shared` die geteilte Bibliothek) und den
  Header `lyric_script.h` mit `lyric.h` darin.

Zwei Teile:
- **S8h1 Kern:**
  - VM: `lyrs_vm_new` (Cache-Verzeichnis oder NULL), `lyrs_vm_host`, `lyrs_vm_load` (Name, Quelle,
    Rechte als Array von `const char *`, `all`, Seed mit eigenem Schalter).
  - Instanz: `init`, `call`, `start`, `step`, `resume`, `abort`, `resting`, `phase`. Das Budget ist ein
    `@Layout(C)`-Struct `lyrs_budget { fuel, deadline_ns, alloc }`, `-1` für „keine Grenze".
  - Werte: Konstruktoren für `void`, `int`, `float`, `bool`, `char`, Text (Zeiger und Länge), Liste und
    Map (aus Arrays von Werten) und Struct (Typname und Felder); Leser für Art, Skalar, Länge, Element,
    Schlüssel, Wert, Typname. Ein Ergebnis liest Art, Wert, Code und Meldung, den Exit-Code.
  - Text nach C kopiert der Host in einen eigenen Puffer (`uint8_t *`, NULL zum Messen):
    `lyrs_*_text(h, buf, cap, &n)` gibt die volle Länge zurück, wie `snprintf`.
  - `lyrs_release` gibt jeden Griff frei.
  - Prüfung: ein C-Test (`tests/c/abi.c`) gegen die statische Bibliothek, in der CI auf allen vier
    Zielen; Spec 13 Regel 11.
- **S8h2 Host-Funktionen aus C:**
  - `lyrs_vm_implement(vm, module, name, fn, userdata)` mit
    `void *(*)(void *userdata, void *caller, void *const *args, int64_t n)`. Ein Ergebnis NULL ist ein
    Scheitern, mit dem Grund aus `lyrs_caller_fail`.
  - Callbacks (`lyrs_caller_invoke`, `lyrs_caller_keep`, `lyrs_instance_invoke`, `lyrs_instance_release`).
  - Griffe des Hosts als Werte, `lyrs_vm_compile` und `lyrs_vm_load_trusted`, `lyrs_set_heap_limit`.
  - Prüfung: derselbe C-Test, erweitert.
- **Entschieden nach Empfehlung:**
  - **Werte als Griffe, je Wert einer** (wie JNI, Pythons C-API). Verworfen:
    - ein Stapel je Instanz wie bei Lua (`lua_push*`/`lua_to*`): weniger Freigaben, aber impliziter
      Zustand, und ein Fehler in der Stapeldisziplin ist still;
    - ein Format für Werte (JSON, MessagePack): eine Funktion statt vieler, aber `int`, `float` und
      `char` verlieren ihre Grenze, und jeder Aufruf kodiert;
    - ein `@Layout(C)`-Wert mit Skalaren inline (wasmtime): spart die Allokation je Skalar, aber zwei
      Formen für einen Wert; der Aufruf aus C ist nicht der heiße Pfad (Messpunkt 4 misst den Start).
  - **Griffe sind Nummern** (`int64_t`, 0 nie gültig) in einer Tabelle des Prozesses unter einer
    Sperre; ein Eintrag hält VM, Instanz, Wert oder Ergebnis. `lyrs_release` nimmt jeden. Ein Griff der
    falschen Art, ein freigegebener oder ein erfundener ist ein Fehler des Hosts mit Status. Verworfen:
    `GcHandle<T>.asPtr()` als `void *` — eine Probe (2026-11-23) zeigt, dass die zweite Freigabe
    desselben Zeigers den Prozess mit einem Segfault beendet; Lyric 5 sagt das so (ein freigegebener
    Root ist mit seinem Speicher weg, `from` ist das Wort des `unsafe`-Blocks). Ein Fehler des Hosts
    soll ein Status sein, kein Absturz. Die Tabelle kostet einen Map-Zugriff je Export.
  - **Jeder Export wirft:** so kommt jeder Fehler als Status an und keiner beendet den Prozess. Die
    eigenen Fehler (`LoadError`, `InstanceMisuse`, `HostMisuse`) gehen über Lyric 5s `lyr_take_error`;
    keine eigene Fehlerform. Die Funde eines `LoadError` außer dem ersten bleiben in S8h1 außen vor.
  - **Text hinein mit Länge, Namen und Quellen als `const char *`.** Ein Wert darf ein NUL enthalten,
    ein Name nicht.
  - **Die Form des Callbacks (offen seit dem Plan):** ein Funktionszeiger mit `userdata` und einem
    Ergebnisgriff, NULL für ein Scheitern. Verworfen: ein Statuscode mit Ergebnis im Zeiger — ein Zeiger
    mehr für dasselbe; eine Signatur je Stelligkeit — nicht über C-Funktionszeiger zu prüfen.

**S8h1, Ergebnis (2026-11-24).** Gebaut wie geschnitten.
- **Gebaut:**
  - `src/abi.lyr` mit 35 Exporten, 36 mit `lyrs_abi_version` (`lyrs_vm_*`, `lyrs_instance_*`, Werte, Ergebnisse, `lyrs_release`).
    Die Nummern liegen in einer `Map<int, Held>` unter einem `Mutex`, die Zählung in einem `Atomic`.
  - Das Budget heißt im Header `lyric_script_abi_Budget`: Lyric 5 setzt den Modulpfad vor den Namen.
  - `version` zog in ein Blattmodul `lyric_script.toolchain`. `lib.lyr` importiert `abi`, und `abi`
    importiert `embed`, das `version` las — ein Zyklus über die Wurzel der Bibliothek.
  - `lyrs_abi_version` bleibt 1: neue Exporte sind kompatibel.
- **Prüfung:**
  - `tests/c/abi.c`, 62 Prüfungen: Skalare, Text mit NUL und zu kurzem Puffer, Liste, Map in ihrer
    Reihenfolge, Panik, Anhalten und `resume`, ein gestarteter Aufruf bis zum Ende, Fehler des Hosts
    (falsche Art, doppelte Freigabe, erfundene Nummer, 0), `abort`.
  - Lokal unter Linux und für Windows quer gebaut (`build --lib --target x86_64-windows-gnu`, über
    WSL ausgeführt), je 62 von 62. Die CI baut und führt ihn auf allen vier Zielen aus.
  - Drei Mutanten in `abi.lyr`, je mit dem C-Test, alle wie vorhergesagt getötet: `lyrs_release`
    behält den Eintrag (2 Prüfungen), die Werte ab dem zweiten gelesen (24), die Art einer Map falsch (1).
- **Offen, klein:** Der Bibliotheksbau warnt viermal über Funktionen, die nur die Kommandozeile ruft
  (`cache.load`, `store`, `clean`, `rights.allowed`). Der Binärbau bleibt ohne Warnung.

**S8h2, Ergebnis (2026-11-24).** Gebaut wie geschnitten, mit zwei Abweichungen.
- **Gebaut:**
  - `lyrs_vm_implement(vm, module, name, run, userdata)`. `run` ist
    `int64_t (*)(void *userdata, int64_t call, int64_t *args, int64_t count)` und antwortet die Nummer
    seines Werts oder 0.
  - Über die Nummer des Aufrufs: `lyrs_call_fail` (Grund), `lyrs_call_throw` (ein Fehler, den die
    Deklaration nennt), `lyrs_call_invoke` und `lyrs_call_keep`.
  - `lyrs_instance_invoke` und `lyrs_instance_release` für behaltene Callbacks; `lyrs_handle` und
    `lyrs_value_handle` für Griffe; `lyrs_vm_compile`, `lyrs_bytes` und `lyrs_vm_load_trusted`;
    `lyrs_set_heap_limit`. 49 Exporte.
- **Abweichungen vom Zuschnitt:**
  - Der Funktionszeiger nimmt und gibt Nummern, nicht `void *`: die Entscheidung für Nummern aus S8h1
    gilt auch hier.
  - `lyrs_call_keep` gibt eine neue Nummer des Hosts für den Callback. Die Nummern der Argumente gehen
    mit dem Aufruf; ein behaltener Callback brauchte sonst eine Nummer, die verfällt.
- **Prüfung:**
  - Der C-Test wächst um ein Host-Modul mit Fehler-Struct, Griffklasse, Callback und Behalten, geladen
    über Bytecode: 99 Prüfungen, unter Linux und quer für Windows je alle grün.
  - Drei Mutanten. Getötet: der Status 0 ungeprüft (der Grund des Hosts fehlt), der Fehler nicht gesetzt.
    Überlebt, wie vorhergesagt: die Nummern der Argumente nicht vergessen. Das ist ein Leck, das kein
    Test sieht, weil die Tabelle nach außen keine Größe hat.

**S8i, Zuschnitt (2026-11-24).** Gelesen gegen Lyric 5s Makros (Spec 11 §5 am Pin, `MacroExpander`,
`examples/macros`):
- Ein Attributmakro sitzt auf **einer** Top-Level-Deklaration, sieht nur sie, als Syntax ohne
  aufgelöste Typen, und gibt Deklarationen zurück, die an ihrer Stelle stehen. Auf einem Modul oder
  einem Member sitzt keins.
- Ein freier Name aus `parseDecls` löst sich an der Einsatzstelle auf. Ein Name mit gesetztem `from`
  löst sich im Modul des Makros auf.
- Ein Makro läuft in den Modulen, die es importieren, nie im eigenen.

Ein Teil, **S8i**:
- `@ScriptApi("game")` auf einem Struct mit statischen Methoden. Das Makro gibt das Struct zurück und
  ein `extend` mit `scriptSource(): string` (die `.lyrs`-Datei) und `register(vm: Vm)`, das `host` und
  je Methode `implement` ruft.
- Die Typen: `int`, `float`, `bool`, `char`, `string`, `void` und Listen und Maps davon, geschachtelt.
  `@Requires` einer Methode geht in die Datei mit. Ein anderer Typ oder eine Methode, die nicht
  statisch ist, ist ein Fehler des Makros an ihrer Stelle.
- Ein Fehler, den eine Methode wirft, ist ein Scheitern des Hosts (`LYS-RT0900`) mit seiner Meldung.
- Prüfung: ein Unit-Test mit einem annotierten Struct — die erzeugte Datei wörtlich, jede Methode aus
  einem Skript gerufen, ein Recht, das fehlt, und ein Fehler.
- **Entschieden nach Empfehlung:**
  - **Der erzeugte Code braucht an der Einsatzstelle keinen Import außer dem Makro.** Er liest über
    Methoden an `Value` (`args[0].asInt()`), baut über Methoden an `Caller` (`caller.int(n)`) und fängt
    Fehler mit `caller.attempt(…)`; nur der Typ `Vm` in `register` trägt `from`. Verworfen:
    - der Host importiert `Value`, `Vm` und die Helfer selbst — ein Makro, das Importe verlangt, die
      der Host nicht schreibt, scheitert mit einer Meldung im erzeugten Code;
    - jeder Name mit `from` über die Konstruktoren von std.syntax — richtig, aber der Baum für eine
      Closure ist zehnmal so lang wie ihr Text.
  - **Ein Struct mit statischen Methoden als Träger.** Verworfen: das Makro auf jeder Funktion — jede
    gäbe ihre eigene Registrierung, und die Datei des Moduls entstünde nirgends; auf dem Modul — das
    erlaubt Lyric 5 nicht.
  - **Structs, Griffe, Callbacks und Fehler des Hosts nicht über das Makro.** Wer sie braucht, schreibt
    die `.lyrs`-Datei selbst (S8f). Das Makro deckt die Funktionen über Werte ab, den häufigsten Fall.

**S8i, Ergebnis (2026-11-24).** Gebaut wie geschnitten; die Prüfung liegt woanders als geplant.
- **Gebaut:**
  - `src/scriptapi.lyr` mit `macro ScriptApi` und dem Attribut `Requires :: [OnMethod]`. Lyric 5 kennt
    ein Attribut nur als Struct mit Marker; der Host importiert es neben dem Makro.
  - Die Lese-Methoden stehen im Rumpf von `enum Value`, nicht in einem `extend`: die Methoden eines
    `extend` sieht die Einsatzstelle nur, wo ihr Modul importiert ist. Im Enum verdecken die Varianten
    `List` und `Map` die gleichnamigen Typen, darum delegieren `asList` und `asMap` an Modulfunktionen.
  - Die Bau-Methoden und `attempt` stehen an `Caller`.
- **Prüfung woanders:** `lyric5 test` expandiert kein Makro, weder in `tests/` noch in `src/`; `run` und
  `expand` tun es (lyric#745, Probe in einem eigenen Paket). Darum:
  - Der Beispiel-Host `examples/hosts/lyric5` benutzt `@ScriptApi` mit allen Typen, einem Recht, einem
    Fehler und einem Mod unter Budget. Die CI führt ihn aus und vergleicht mit `expected.txt`. Er ist
    zugleich der Lyric-5-Host des S8-Abschlusses.
  - Der Doctest im Moduldoc expandiert das Makro und prüft die erzeugte Datei.
  - `tests/scriptapi.lyr` prüft die Helfer ohne Makro (drei Tests). 482 Tests, 878 Konformanzfälle.
  - Drei Mutanten, alle getötet: `@Requires` nicht in der Datei (die Ausgabe des Hosts weicht ab),
    `asInt` falsch, `ofMap` ohne Werte.
- **Nebenbefund S8h:** Die CI unter Windows scheiterte am Archivieren der Bibliothek — alle Objekte auf
  einer Kommandozeile (lyric#746). Windows baut jetzt die DLL, gelinkt über eine Response-Datei, und
  der C-Test linkt ihre Importbibliothek; quer gebaut geprüft.

**S8, Abschluss (2026-11-24).**
- **Beispiel-Hosts:**
  - `examples/hosts/lyric5` (S8i) mit `@ScriptApi`.
  - `examples/hosts/c/host.c` über die C-ABI: dasselbe Spiel, ein Mod unter Budget, ein Recht, das
    fehlt.
  - Die CI führt beide auf allen vier Zielen aus und vergleicht mit `expected.txt`.
- **Messpunkt 4** (`bench/README.md`, Erwartung vorab):
  - Die erste Messung verfehlte den Speicher um das Achtfache: 807 KiB je leerer Instanz, 357 KiB
    davon lebend schon vor `init`. Jede Instanz trug ihr eigenes Modul.
  - Nach der Änderung hält eine leere Instanz 17,7 KiB lebend. Die erste Instanz aus Bytecode in einem
    frischen Prozess braucht in Release 1,55 ms.
  - Beide Ziele halten. Nicht gehalten: die erste Instanz aus Quelltext, 270 ms in Debug; Release
    scheitert dort am Stack (P48).
  - Die Regel aus 11 Perf, „verfehlt um mehr als 2× → neu schneiden“, griff nicht: die Ursache war eine
    Abweichung vom Entwurf (01 S9, 11 Thr), kein Ziel, das der Entwurf nicht hält.
- **Geteilter Code:**
  - Die `Vm` hält jedes Modul, das sie übersetzt oder dekodiert, unter seinem Schlüssel; ihre
    Instanzen teilen es.
  - Bytecode wird unter dem Hash der Quelle aus seinem Kopf und seiner Länge gehalten, ein Treffer nur
    bei gleichen Bytes. Verworfen: SHA-256 über alle Bytes, in Debug dreimal so teuer wie das
    Dekodieren.
  - Die Typen werden einmal nummeriert, bevor eine Instanz sie liest.
  - Prüfung: zwei Unit-Tests (geteilter Code, eigene Globals; ein geändertes Byte im Rumpf wird neu
    dekodiert), zwei Mutanten.
- **P70 entschieden**, das engere Versprechen: deterministisch sind die Werte und, mit Seed, die
  Hashes; das Verschränken um ein `sleep` und eine Deadline folgen der Wanduhr (Spec 13 Regel 9, 01 S8).
- **Bereichszeilen gegen den Code** (01 S1–S11; 11 Thr, Emb, Hst, Perf):
  - Gebaut: S1–S6, S8, S11, Thr, Emb a und b, Hst, Perf.
  - S9 war es erst mit dem geteilten Code.
  - Offen: S10s „Strukturprüfung nur in Tests und Debug“ — der Compiler prüft jede Ausgabe (P71).
  - S7a–d (Hot-Reload) gehören zu S9.
- **Lyric 5:** lyric#745 (`lyric5 test` expandiert keine Makros), lyric#746 (das Archiv der Bibliothek
  unter Windows), lyric#747 (`Mutex<Map<…>>` als Feld).

**S8 ✔, Zusammenführung mit SC (2026-12-17).** S8 entstand vor SC und kam danach auf `main`.
- **Nummern:** Bytecode-Format 54; `LYS-SEM0907`–`0909` von S8 sind `0930`–`0932`; Spec 12 Regel 37 ist
  42, Spec 17 Regeln 2–5 sind 3–6; P49–P51 sind P69–P71.
- **Rechte:** Ein Bereich aus `--allow` gilt auch neben einem Eintrag der Vertrauensliste, der die Klasse
  ganz gibt. Ein Lauf ohne Bereich hat keine Schranke an den Dateiaufrufen. Die Suche nach der Datei eines
  Programms (`.cmd` unter Windows) gehört zu `process` und wird von den Bereichen nicht beschränkt.
  `clock` hält nur der Lauf von der Kommandozeile, eine eingebettete Instanz bekommt es vom Host.
- **Bei der Prüfung gefunden und behoben:** Breite und Genauigkeit eines Formats kosteten nichts (01 S5c);
  `remove`, `removeDir` und `rename` erreichten einen Link außerhalb der Bereiche, der hineinzeigt, und das
  Schreiben über einen Link ins Leere verließ sie (01 S3); ein abgebrochenes Befehlsliteral ließ sein Kind
  laufen (P54).

## S9 — Slices (Plan, 2026-12-18)

Entscheidungen: 01 S7a–d und der Ablauf „Reload" dort; 11 (Umbau am Ort); 12 Optionen (`run --watch`).
Gelesen gegen den Code: Das Modul (`Module`, Format 54) trägt weder die Namen noch die Typen seiner
Top-Level-Bindungen, und ein `TypeDesc` kennt die Namen seiner Felder, nicht ihre Typen. Ein Deskriptor
gehört seinem Modul; nach einem Reload zeigen alle übernommenen Objekte auf Deskriptoren des alten.
`ScriptObject.version` und `CallResult.Stale` stehen seit S1e und S8a bereit und sind unbenutzt.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S9a Zustandstabelle** | das Modul trägt je Top-Level-Bindung Name (mit Modul), `var`/`let`, Typ als kanonischer Text und ihre Slots; je deklariertem Typ die Felder mit Name, Typtext und Slot; Format 55; keine Wirkung auf einen Lauf | Unit-Tests der Tabelle; Kodieren und Dekodieren; die Suite bleibt grün |
| **S9b Vergleich und Plan** | reine Funktion alt/neu → Übernahmeplan: je Bindung *übernommen* (`var`, gleicher Typ), *neu berechnet* (`let`, neue `var`), *zurückgesetzt* (Typ geändert), *weggefallen*; je Typ *gleich* oder *umgebaut* mit Feldern neu/entfernt/geändert; der Bericht als Wert (01 S7a) | Unit-Tests je Zeile der Tabelle |
| **S9c `reload`** | `inst.reload(quelle)` nur im Ruhezustand: übersetzen (Fehler: nichts ändert sich), Tasks mit `Cancelled` abbrechen, `defer` läuft auf altem Code (S7b), Code und Globals tauschen, `var` nach Plan übernehmen, Top-Level neu ausführen ohne die Initialisierer übernommener `var` (S7d); alle übernommenen Objekte auf die Deskriptoren des neuen Moduls umhängen; Callbacks und Registrierungen der Instanz verwerfen, ein alter Funktionswert ist `.Stale` (S7c) | Unit-Tests: Zähler überlebt, `let` neu, Anweisungen erneut, Task abgebrochen mit `defer`, Übersetzungsfehler lässt alles stehen, `.Stale` |
| **S9d Umbau am Ort** | Objekte umgebauter Typen, erreicht über Globals und Host-Referenzen: dieselbe Identität, neue Felder mit ihrem Default, entfernte fallen weg, ein Feld mit geändertem Typ auf den Default (ohne Default: die Bindung wird zurückgesetzt); Enums mit neuen oder entfernten Varianten | Unit-Tests je Fall, Identität über eine Host-Referenz geprüft |
| **S9e `@Migrate`** | das Attribut in der geschlossenen Liste: `@Migrate fn score(old: int): float` für eine Bindung, deren Typ sich ändert; geprüft gegen den alten Typ beim Reload; die Hooks rechnen auf Kopien vor dem Tausch; wirft einer, bleibt die alte Version, ohne ihre Tasks (01, „nicht ganz atomar") | Unit-Tests: Hook läuft, Hook wirft, Hook passt nicht |
| **S9f Werkzeug und Grenze** | `run --watch`: Reload bei geänderter Datei, Bericht auf stderr, ein Übersetzungsfehler zeigt die Diagnosen und lässt den Lauf stehen; C-ABI `lyrs_instance_reload` mit dem Bericht; Spec 17 und 13, Konformanzfälle (die Form eines Falls mit zwei Quellen entscheidet dieser Slice) | CLI-Test; C-Test; Fälle |
| **Abschluss** | die Beispiel-Hosts laden einen Mod neu und behalten seinen Zustand, in der CI; STATUS, CHANGELOG, Tag `s9-complete` | Reload-Testsuite; Beispiel-Hosts |

Reihenfolge: a vor b vor c; d und e nach c; f nach e. Austrittskriterium: ein Mod lädt neu und behält
Zustand; die Reload-Testsuite läuft in der CI.

**S9a ✔, S9b ✔ (2026-12-20).** Die Tabelle trägt zusätzlich je Typ seine Art (`struct`, `class`, `enum`,
`variant`) und je Instanz eines generischen Typs einen eigenen Eintrag unter ihrem Typtext; der Vergleich
steht in `src/vm/reload.lyr` (`planReload`, `reportOf`, `reportText`).

**S9c ✔ (2026-12-21).** `Instance.reload` und `Vm.reload`; Bytecode-Format 56 (`jump.carried` vor dem
Initialisierer jedes Top-Level-`var` eigener Module). Vorsichtig bis S9d: eine Bindung wird zurückgesetzt statt
übernommen, wenn ihr Wert einen Funktionswert, eine Coroutine oder einen laufenden Task hält, wenn ihr Typ einen
geänderten Typ erreichen kann (auch ein Enum ohne Felder, dessen Wert nur seine Nummer ist), oder wenn ein
Deskriptor im neuen Modul kein eindeutiges Gegenstück hat. Abweichung vom Auftrag: die Tasks werden vor der
Entscheidung über die Übernahme abgebrochen, weil ein `defer` die Daten noch ändern kann. Offen für S9f: eine
Instanz, die nicht über `Vm.load` entstand (CLI), kennt ihre Rechte nicht.

**Zuschnitt S9d (2026-12-21).** Umgebaut wird, was der Gang über den Heap als Objekt findet: Objekte von Klassen,
Structs und Varianten. Ein Default eines neuen Felds ist eine eigene Funktion des neuen Moduls; liest er eine
Global, gilt das Feld als ohne Default. Scheitert ein Default, bleibt die alte Version ohne ihre Tasks (wie bei
`@Migrate`). Ein Enum ohne Felder wird nur übernommen, wenn die alten Varianten ein Anfang der neuen sind; bei
Umordnung oder Wegfall bleibt die Bindung zurückgesetzt, bis ein typgeführter Gang über die Slots existiert
(nach 1.0 oder auf Bedarf).

**S9d ✔ (2026-12-21).** Bytecode-Format 57: der Default eines Felds ist eine eigene Funktion
(`FieldDecl.init`). `carryOf` in `src/vm/reload.lyr` entscheidet, welche Typen übernommen, umgebaut oder
gesperrt sind. Das Budget eines Reloads gilt für den ganzen Reload: Abbruch der Tasks, alle Defaults und das neue
Top-Level zehren davon; reicht es für das Top-Level nicht, steht die neue Version und der Host setzt mit `resume`
fort. `Reloaded.applied` sagt, ob die neue Version steht. Ein Struct liegt nie inline, immer als eigenes Objekt.

**Zuschnitt S9e (2026-12-21).** Ein `@Migrate`-Hook gehört zu einer Top-Level-`var` desselben Moduls mit seinem
Namen; er selbst ist kein Name im Geltungsbereich. Er läuft nur, wenn die Bindung sonst zurückgesetzt würde, weil
ihr Typ sich geändert hat. Passt sein Parametertyp nicht zum alten Typ oder erreicht er eine Global, wird der
Reload abgelehnt, bevor etwas angefasst ist. Der Hook bekommt den alten Wert selbst, keine tiefe Kopie: scheitert
er, werden Umbau und Deskriptoren zurückgenommen; was er an Objekten geändert hat, die er bekam, bleibt.

**S9e ✔ (2026-12-21).** Bytecode-Format 58 (`Module.migrates`), `BindingFate.Migrated`, `ReloadReport.migrated`,
`MigrateError`; Diagnosen `LYS-SEM0933` bis `0937`. Genauer als der Zuschnitt: was ein Hook in einem Objekt
änderte, das im selben Reload umgebaut wurde, geht mit der Rücknahme verloren; in einem nicht umgebauten bleibt
es. Offen, älter als S9: ein `var` und eine `fn` gleichen Namens im selben Modul werden ohne Diagnose angenommen,
die `fn` ist dann nicht erreichbar.

**Zuschnitt S9f (2026-12-21).** Zwei Teile. S9f1 im Compiler: `run --reload <datei>` (wiederholbar) lädt nach dem
Ende des Top-Levels der Reihe nach jede Datei als neue Quelle und schreibt den Bericht auf stderr; das ist die
Form eines Konformanzfalls mit mehreren Quellen. `run --watch` hält den Lauf offen und lädt bei geänderter Datei
neu; läuft das Top-Level noch, wird es abgebrochen, und steht die Instanz danach nicht bereit, beginnt der Lauf
neu. Dazu `lyrs_instance_reload`. S9f2 in lyric-spec: Kapitel 17 und 14, Konformanzfälle.

**S9f1 ✔ (2026-12-21).** `run --reload`, `run --watch` (`src/livereload.lyr` entscheidet, `src/cli.lyr` führt aus),
`lyrs_instance_reload` mit `lyrs_reload_applied`, `_report`, `_abandoned`, `_result`; die ABI-Version bleibt 1.
Diagnosen `LYS-CLI0013` bis `0015`. Neu: `Instance.idle(budget)` lässt Tasks und Timer laufen, die ein beendetes
Top-Level hinterließ. Befund: `abort` hinterlässt immer `Ended`; ändert sich die Datei, während das Top-Level noch
läuft, beginnt `--watch` deshalb immer neu und behält keinen Zustand. Nicht geprüft: die Rechte-Abfrage am
Terminal bei einem Reload, und `--watch` mit `--json` als Prozesstest.

**Format (2026-12-21).** Der Formatter von 5.1.1 weicht von 5.0.2 nur in der Schreibweise eines Lambdas als
letztem Argument ab. Mit dieser Rückwandlung trifft er alle 100 Dateien von `b692936` exakt; der Stand ist damit
gegen das Format der CI geprüft.

**S9f2 ✔ und Abschluss ✔ (2026-12-21).** Spec: Kapitel 17 (Regeln 7–14), 14 (Regeln 8 und 9), 13 (Regel 12),
11; 59 Konformanzfälle zum Reload, im Runner `run-option:` und `in-case-dir`. Abschluss: jede Meldung der CLI
leert zuerst stdout; unter `--json` ist jede Meldung eines Reloads ein Objekt; beide Beispiel-Hosts laden einen
Mod neu und behalten seinen Zustand. Austrittskriterium erfüllt, sobald die CI auf allen Plattformen grün ist.

## Toolchain bis 1.0 (Entscheidung des Maintainers, 2026-12-27; ersetzt die vom 2026-12-20)

- **Lyric-Script 1.0 steht auf Lyric 5.1.1.** 5.2 ist nicht erschienen, und 5.0.2 baut keine brauchbare Release-Fassung
  (lyric#667, mit 5.1.0 geschlossen). `lyric.toml`, `lyric5.pin`, der Beispiel-Host und die CI wechseln
  einmal (Slice S10k), mit ihnen das Format der Dateien, in denen 5.1.1 anders schreibt.
- **Lyric 5.2 kommt in einer 1.x**, ebenso die Analyse zu SIMD und Rohkomponenten (Unmanaged) aus 5.3.

## Der Weg zur 1.0 (Entscheidung des Maintainers, 2026-12-27)

**1.0.0 ist der Kern.** Lyric-Script bietet Bausteine für jeden Abnehmer: Einer darf etwas anstoßen, gebaut wird es für alle, und die
Einbettung selbst ist seine Sache. Der Schnitt gilt vor den Zeilen S11 bis S15 oben:

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S10j Bausteine der Einbettung** ✔ 2026-12-28 | ein Aufruf des Hosts kostet höchstens 5 µs (vorher 6,5, jetzt unter 2); `spent`, `haltedAt`; `cancel` verwirft einen angehaltenen Aufruf und behält die Instanz; eine Host-Funktion lässt ihren Task auf eine spätere Antwort des Hosts warten; `startInvoke`; der Host baut ein Skriptobjekt mit Feldern nach Namen und behält es über ein Neuladen | Unit-Tests, Kapitel 13, ein Beispiel-Host |
| **S10l Die C-ABI zieht nach** ✔ 2026-12-28 | dieselben Bausteine und das Terminal (P75) für einen Host in C | `tests/c/abi.c`, der C-Beispiel-Host |
| **S10k Toolchain 5.1.1** ✔ 2026-12-28 | der Wechsel; ein Release-Build in der CI, der die ganze Konformanz besteht (P31, P46, P48, P58); die Messpunkte im Release-Build | CI auf allen vier Zielen |
| **S11a `test`** ✔ 2026-12-28 | `lyric-script test`: `@Test` in den Dateien eines Pakets oder in genannten, Filter, `--json`, Exit 0/1 | Fälle der Kommandozeile |
| **S11b `fmt`** ✔ 2026-12-28 | `lyric-script fmt`, `--check`, `--diff`: ein Stil, Kommentare bleiben, zweimal formatiert ist einmal formatiert | die `std/*.lyrs` und alle Beispiele als Prüfmenge |
| **S11c `explain`** ✔ 2026-12-28 | `explain LYS-…` aus `diagnostics.toml`, ins Programm eingebettet | Fälle |
| **S12a Haltepunkte in der VM** ✔ 2026-12-28 | die Einbettungs-API hält an Datei und Zeile, geht Schritt für Schritt, zeigt Rahmen, Namen und Werte; ohne Debugger kostet es nichts Messbares | Unit-Tests, Kapitel 13 |
| **S12b `dap`** ✔ 2026-12-29 (in VS Code versucht) | `lyric-script dap`: das Debug-Protokoll über die Standardströme, auf S12a | ein Testclient, ein gängiger Editor |
| **S13a Archive** (gebaut 2026-12-28; ✔ nach dem ersten Probelauf der CI auf allen vier Zielen) | je Tier-1-Ziel ein Archiv mit `lyric-script` und `lys`, den Lizenzhinweisen Dritter und einem festen Ziel (Grundausstattung der CPU, glibc 2.31, macOS 13), `SHA256SUMS`, gebaut von der CI am Tag | herunterladen, entpacken, `hello` läuft |
| **S14a Durchsicht** ✔ 2026-12-29 | jeder offene Punkt in STATUS: Was nach 1.0 ein Bruch wäre, wird vorher entschieden; der Rest bekommt „1.x" | STATUS |
| **S14b Guide, Spec** ✔ 2026-12-29 | ein kurzer Guide (Einstieg, Skripte, Einbetten), CHANGELOG, die Spec auf 1.0.0 | Beispiele des Guides laufen in der CI |
| **S14c Funde der Abnahme** (begonnen 2026-12-30) | was ein erster fremder Host und seine Skripte fanden: erst was nach 1.0 ein Bruch wäre, dann Fehler, dann Komfort | je Fund ein Test, der vorher scheiterte |
| **S15 Release** | Checkliste, Tag `v1.0.0` | ein fremdes Paket bindet den Tag als Git-Abhängigkeit ein und läuft |

**In 1.x:** Sprachserver, REPL, Editor-Erweiterungen, `tree-sitter`, `doc`, `api`, Lints und `fix` über das Vorhandene hinaus, Doc-Tests, `pack`,
minisign und der `dev`-Kanal, die Migration von 4.6. Ebenso P63 (Systemangaben), P64 (Kurzformen von `Command`), P67 (`Result<T, E>`)
und P73 (`https`): Sie kommen hinzu und ändern nichts.

## Uhren aus der Runde „Script-Charakter" (2026-11-18, neu gestellt 2026-12-10)

Bereich 15 entschied am 2026-11-18 fünf Punkte und stellte sie auf S10 (C5, C4, C2), S11 (C1) und
S12 (C3). **Seit 2026-12-10 (15 C9) stehen C1–C8 im Meilenstein SC**, direkt nach S7; in S12 bleibt
das REPL, das den Weg von `-e` teilt, in S10 bleibt `Codable`. Die Prüfung je Punkt sind
Konformanzfälle und, für C1, C3 und C8, Fälle der Kommandozeile.

## S10 — Slices (Plan, 2026-12-23)

Entscheidungen: 12 (Module, Src, Rechte), 09 Rf (Reflexion), 05 Syn (`Codable` aus der festen Liste), 02 K4, 15 C7
(Zielprogramm „Daten“). Es fehlen genau die Module `encoding`, `hash`, `uri`, `compress`, `crypto`, `toml`, `reflect`,
`codec`, `net`, `http`, `term`; alle anderen der Liste in 12 stehen. Jeder Slice bringt das Modul, seine Tests, den
Text in Kapitel 12 der Spec und Konformanzfälle; die Spec sammelt sich lokal und wird mit dem Abschluss gepinnt.

| Slice | Inhalt | Prüfung |
|---|---|---|
| **S10a reine Adapter** | `encoding` (Base64, Hex, UTF-Formen), `hash`, `uri`: API wie Lyric 5, an Script-Typen angepasst, kein Recht, Kosten nach Eingabelänge | Unit-Tests, Fälle |
| **S10b `compress`, `crypto`** | gzip/zlib/deflate über `Bytes` und über `Reader`/`Writer`; `crypto` mit dem, was Lyric 5 bietet; ungeseedeter Zufall gehört zu `clock` (01 S8) | Unit-Tests, Fälle, Rundlauf |
| **S10c `toml`** | Wert-Enum nach dem Vorbild von `Json` (`parse`, `format`, Zugriffe), Fehler mit Zeile und Spalte | Unit-Tests, Fälle, Rundlauf |
| **S10d `reflect`** | Daten-Attribute (Art 1, aus P43) und die Lese-Reflexion nach 09 Rf: `reflect.typeOf(x)`, `TypeInfo.of<T>()`, Felder mit `get`, Varianten, Konformanzen, Attribute; Enums `name()`, `variants()`, `fromName`; Funktionen eines Moduls | Unit-Tests, Fälle; `typeOf([1, 2])` sagt `int[]` |
| **S10e `codec`** | `Codable` in der Syntheseliste des Compilers (05 Syn); `json.decode<T>`, `json.encode`; dasselbe für `toml`; Feldnamen über Attribute | Unit-Tests, Fälle, Rundlauf |
| **S10f `net`** | TCP und UDP unter dem Recht `net` mit Scopes (01), Warten als Task mit Abbruch (07 Wait) | Unit-Tests gegen die eigene Schleife, Fälle |
| **S10g `http`** | `std.net.http`: Client und Server über Lyric 5, Recht `net`; TLS so weit Lyric 5 es bietet | Unit-Tests Client gegen eigenen Server, Fälle |
| **S10h `term`** | Farben, Größe, roher Modus, wie Lyric 5; ohne Terminal bestimmt | Unit-Tests, Fälle |
| **Abschluss** | Zielprogramm „Daten“ (`examples/targets`, JSON über HTTP gegen einen eigenen Server) in der CI auf allen Tier-1-Zielen; STATUS, CHANGELOG, `spec.pin`, Tag `s10-complete` | Zielprogramm; Suite |

Reihenfolge: a, b, c unabhängig; d vor e; f vor g; h frei. Austrittskriterium: „Daten“ läuft in der Form von 15 C7.

**S10a ✔ (2026-12-23).** `std.encoding`, `std.hash`, `std.uri` mit 16 Natives, Regeln 43–45 in Kapitel 12, 15 Fälle.
`DefaultHasher` fehlt mit Absicht (je Prozess gesät, 01 S8), ebenso die Ganzzahlen fester Breite aus Bytes. Hashes sind
die 64 Bits als `int`, `hex64` schreibt sie ohne Vorzeichen.

**Zuschnitt S10b (2026-12-23).**
- Entpacken arbeitet in Schritten begrenzter Ausgabe, jeder vor seiner Arbeit bezahlt: eine kleine Eingabe mit riesiger
  Ausgabe hält am Budget, nicht am Speicher des Prozesses.
- Die `*Writer` komprimieren fortlaufend; die `*Reader` lesen den komprimierten Rest ihrer Quelle beim ersten `read`
  ganz ein, weil der Dekoder von Lyric 5 seine Quelle selbst zieht und ein Native keinen Script-Reader rufen kann.
  Das steht als Abweichung in der Spec.
- Zufall vom System (`randomBytes`) steht in `std.crypto.system` unter dem Recht `clock`, wie `std.random.system`; der
  Rest von `std.crypto` braucht kein Recht.

**S10b ✔ (2026-12-24).** `std.compress`, `std.crypto`, `std.crypto.system`, Regeln 46–48, 14 Fälle; gegen Pythons `gzip`,
`hashlib` und `hmac` in beide Richtungen geprüft. Zwei Befunde außerhalb des Slices:
- **Lyric 5s `DeflateWriter` schreibt falsche Daten**, wo ein Block sich von selbst füllt (16384 Symbole) und roh
  abgelegt wird: 40000 kaum komprimierbare Bytes auf den Stufen 1, 6 und 9 kommen ab Byte 16448 falsch zurück, ohne
  Fehler, wenn das Format keine Prüfsumme hat (nachgestellt in reinem Lyric 5.1.1). `src/vm/packing.lyr` umgeht es mit
  einem Flush nach je 16383 Bytes; fällt weg, sobald Lyric 5 berichtigt ist.
- **Ein generisches Interface-Mitglied tut über eine Schranke nichts**: `fn f<D :: [I]>(d: D) = d.make(5)` mit
  `fn make<T>(x: T)` läuft nie in den Rumpf und gibt, was im Register steht; ebenso aus einem Default-Rumpf
  (`this.make(x)`). Der Aufruf am konkreten Typ und das statische Mitglied stimmen. Älter als S10 (P72).
- Ein Schritt des Entpackens bezahlt die Eingabe ganz im Voraus; eine Eingabe aus leeren Blöcken arbeitet dann bis zu
  3,8 µs je Byte ohne Halt. Budget ist gedeckt, eine Zeitgrenze (S8b2) greift erst danach.

**Zuschnitt S10b2, P72 (2026-12-24).** Vor S10d und S10e, denn `Codable` ist ein generisches Mitglied. Wo der Aufruf
übersetzt wird, wird er berichtigt; was der Compiler nicht übersetzen kann, ist ein Fehler zur Übersetzungszeit, nie ein
stiller Aufruf ins Leere. Der Code-Erzeuger und die Strukturprüfung weisen einen Aufruf über einen leeren Platz der
Tabelle ab.

**S10b2 ✔ (2026-12-24).** Ursache war kein leerer Platz der Tabelle: Der Aufruf über die Bedingung verlor die
Typargumente des Mitglieds und lief in die Vorlage, deren Rumpf erst eine Kopie auflöst. Jetzt ruft er die Kopie des
Mitglieds mit diesen Argumenten; ein Interface mit generischem Mitglied ist generisch über `Self`, seine Vorgaben werden
je Typ kopiert. Der Platz in der Tabelle bleibt leer, und ein Aufruf darüber ist `LYS-ICE0001` zur Übersetzungszeit.
Kopien, die ohne Ende wachsen, sind `LYS-SEM0197`; vorher stürzte der Compiler ab. Mitbehoben: Ein Lambda über eine Liste
eines Typparameters, der nicht der erste ist, las den falschen Elementtyp. Spec 05 Regel 10, 9 Fälle. Der Bytecode der
Programme ohne solche Mitglieder bleibt gleich groß. Offen: `throws E` eines Mitglieds, über die Bedingung gerufen,
verlangt ein `throws` mit dessen Namen (`LYS-SEM0034`); ein Interface, das aus anderem Grund generisch über `Self` ist und
selbst Parameter hat, weist eine Vorgabe ab, die `this.m(e)` ruft.

**Zuschnitt S10c (2026-12-24).** `enum Toml` nach dem Vorbild von `Json` mit einer Variante für Datum und Zeit; `parse`
über Lyric 5, `format` in der Form, die Lyric 5 schreibt; ohne `decode`/`encode`, die mit S10e kommen.

**S10c, geändert (2026-12-24): `toml` in Script statt über Lyric 5.** Lyric 5.1.1 nimmt Dokumente an, die TOML 1.0.0
verbietet (`a = {}` und danach `[a.b]`; eine Tabelle, die ein Punktschlüssel erweitert hat, neu definiert; U+007F in
Text), und seine Tabelle sucht linear: 2000, 4000, 8000 Schlüssel brauchen 0,4 s, 1,9 s, 9,5 s (Debug). Ein Native, der
nach Textlänge bezahlt, ließe fremden Text weit über das Budget laufen. `std/toml.lyrs` liest und schreibt deshalb
selbst, wie `std/json.lyrs`; Maßstab ist TOML 1.0.0, geprüft gegen Pythons `tomllib`. Fehlende Schlüssel geben
`Toml.Null` wie bei `Json`; `format` wirft, wo TOML etwas nicht sagen kann. Datum und Zeit sind ein eigener Typ des
Moduls, weil die Typen von `std.time` nur mit dem Recht `clock` zu nennen sind.

**S10c ✔ (2026-12-24).** `std/toml.lyrs`, Regel 49, 9 Fälle, 23 Tests. Gegen `tomllib`: 18 000 erzeugte Dokumente, die
einzigen Abweichungen sind ganze Zahlen jenseits von 64 Bit, die TOML 1.0.0 als Fehler verlangt, und das Jahr 0, das
Python nicht kennt. Die Tests der Linearität zählen Arbeit im Budget statt Zeit. Lesen braucht je Byte rund das
Anderthalbfache von `json`.

**Zuschnitt S10d (2026-12-24).** Drei Teile, in dieser Reihenfolge.

- **d1 Daten-Attribute.** Ein Attribut ist ein Struct, das einen Zielmarker aus `std.reflect` trägt: `OnFunction`,
  `OnType` (Struct, Klasse, Enum), `OnInterface`, `OnField` (auch benannte Felder einer Variante), `OnVariant`, `OnAny`.
  Es gibt die Marker, deren Attribute die Reflexion liest; Methoden und Parameter folgen, wenn sie jemand lesen kann.
  Schreibweise wie Lyric 5: `@Route { path = "/x" }`, und `@Route("/x")`, wo genau ein Feld keinen Default hat. Argumente
  sind Literale, Listen davon, `let`-Konstanten des Moduls oder eines importierten (P69), Varianten ohne Nutzlast. Namen
  der Compiler-Liste gewinnen nicht über ein eigenes Struct gleichen Namens: Identität am vollen Pfad.
- **d2 `std.reflect`.** `reflect.typeOf(x)`, `TypeInfo.of<T>()`, `reflect.fields(x)`. Umsetzung ohne Tabelle in der VM: Der
  Compiler schreibt je Typ eine versteckte Funktion, die sein `TypeInfo` baut, und legt sie in einen Platz der
  Methodentabelle, so wie die `Debug`-Form ihren hat (`debugSlot`) — nur in Programmen, die `typeOf` oder `of` rufen. Damit
  zahlt niemand, der nicht fragt, das Budget zählt sie wie jeden Code, und ein Reload braucht nichts Neues. `name` und
  `kind` sind Felder; was auf andere Typen führt, sind Methoden, weil Typen sich selbst enthalten. Sichtbar ist, was an
  der Aufrufstelle sichtbar ist (09).
- **d3 Enums und Module.** `e.name()`, `E.variants()`, `E.fromName(s)` ohne Import; ein eigenes Mitglied des Namens gewinnt.
  `reflect.module("pfad").functions()` und `reflect.module()` für das eigene Modul: Name, Attribute, Funktionswert als
  `Any`; der Pfad ist ein Literal und nennt ein geladenes Modul.

**S10d2, geändert (2026-12-24): Daten statt Code.** Der Prototyp mit einer versteckten Funktion je Typ machte ein leeres
Skript um 173 % größer, sobald es `typeOf` auf ein `Any` rief (169 Funktionen allein für das Prelude), und um 46 % für
`typeOf([1, 2])`; auch ohne Felder und Konformanzen blieb es über 100 %. Der Compiler schreibt jetzt einen Abschnitt `reflect` in
den Bytecode (Format 59), nur in Programmen, die fragen: je Typ Name, Modul, Art, Felder mit Ort und Sichtbarkeit,
Varianten, Konformanzen; Attribute bleiben Code. `TypeInfo` hält den Deskriptor und das fragende Modul, Natives lesen den
Abschnitt. Grenzen: 40 % mit allen Typen, 20 %, wo der Typ beim Übersetzen feststeht.

**S10d2 ✔ (2026-12-24).** `typeOf`, `TypeInfo.of`, `reflect.fields`; Kapitel 11 Regeln 8–15, 14 Fälle, 7 Tests. Über einem leeren
Skript: 17,9 % mit allen Typen, 11 bis 15 % bei bekanntem Typ, 12 Bytes ohne Reflexion. Mitbehoben: Ein Tupel hinter
`Debug` oder `Any` beendete die VM beim Drucken; `f<A<B>>()` mit `>>` am Ende einer Typliste ließ sich nicht lesen.

**S10d3, geändert (2026-12-24).** Eine Funktion eines Moduls gibt ihren Wert mit `value<F>(): ?F`, `null`, wo ihr Typ nicht genau
`F` ist, statt als `Any`: Kein `Any` hält in Script einen Funktionswert (`LYS-SEM0131`), und das bleibt so. `attributes()`
eines `TypeInfo` aus der Zeit vor einem Reload antwortet aus der laufenden Version und bricht nur ab, wo es den Typ, das
Feld oder die Variante nicht mehr gibt; `TypeInfo` ist auch `Hashable`. Dazu die Reparatur eines `is` gegen einen Typ aus
einem Typparameter (`T[]` bei einem Struct), das in einer generischen Funktion falsch antwortet.

**S10d1 ✔ (2026-12-24).** Die sechs Marker in `std/reflect.lyrs`, Attribute an Feldern und Varianten, die drei
Schreibweisen, `let`-Konstanten (P69); Kapitel 11 Regeln 2–7, 15 Fälle, 22 Tests. Der Compiler hält die geprüften Werte je
Deklaration in `Program.attributes`; in den Bytecode kommt noch nichts. Entschieden beim Bau:
- Ein Literal, das ein Literal-Protokoll bauen würde (`Json`, `Set`, ein eigener Typ aus Text), ist keine Konstante: Das
  Protokoll ist ein Aufruf. Zulassen lässt es sich später, ohne etwas zu brechen.
- Eine `let`-Konstante steht für ihren Wert. Wenige verschachtelte Listen beschäftigten den Compiler so ohne Ende; ein
  Attribut hat jetzt höchstens 10000 Teile, durch höchstens 100 `let`s (`LYS-SEM0066`).
- Ein eigenes Struct `Requires` oder `Migrate` verdrängt die Anweisung des Compilers, auch ohne Marker; in einem
  Host-Modul nicht, weil der Lader die Rechte dort am Namen liest.
- Mitbehoben, älter als S10: Ein `using let` oder `defer` als erste Anweisung eines Skripts sah dessen Importe nicht.

**Zuschnitt S10f (2026-12-24).** Neben S10d, weil er den Checker nicht berührt. API wie Lyric 5 `std.net`: `IpAddr`,
`SocketAddr`, `TcpListener`, `TcpStream` (ein `Reader` und `Writer`), `Shutdown`, `UdpSocket`, `resolve`; wartende Natives wie
die von `process`, ein Abbruch beendet das Warten. Bereiche: `net=host`, `net=host:port`, IPv6 in Klammern; geprüft wird
beim Aufruf, `connect`, `sendTo` und `bind` an der Adresse, `resolve` am Namen. Eine Adresse liegt im Bereich eines Namens,
wenn dessen Auflösung sie in diesem Lauf ergeben hat. Was außerhalb liegt, ist `IoError` der Art `PermissionDenied` wie bei
Dateien.

**S10f ✔ (2026-12-24).** `std/net.lyrs` über 14 Natives (`src/vm/net.lyr`), Regel 50 in Kapitel 12, 17 Regel 6, 14 Fälle, 30
Tests, alle an der eigenen Schleife. Adressteile und Ports sind `int`, geprüft beim Benutzen. Ein Abbruch nimmt nichts:
5000 abgebrochene `read` und `accept`, gegen ein gleichzeitiges Senden oder Verbinden, verloren kein Byte und keine
Verbindung. Lyric 5 hält je Richtung einen Wartenden: Ein zweiter Leser ist ein Fehler, Schreibende warten aufeinander.
`exit`, Abbruch und `close` der Instanz schließen die Sockets. Offen: Nach einem Reload bleibt ein Socket, den das Skript
nicht mehr hält, bis zum Ende der Instanz gebunden; Linux und macOS prüft erst die CI; ob ein Kindprozess Sockets erbt,
ist ungeprüft.

**Zuschnitt S10g (2026-12-24): `std.net.http` in Script statt über Lyric 5.** Ein Handler ist eine Script-Funktion, die ein
Native nicht rufen kann; über `std.net` geschrieben braucht das Modul kein Native, bezahlt wie jedes Skript, und die Bereiche
von `net` gelten auch für das Ziel einer Umleitung. Lyric 5s `std.http` gibt Namen und Verhalten vor, RFC 9110 und 9112
entscheiden. Strenger als dort: Der Text eines Fehlers im Handler geht nicht an den Client, `Content-Length` neben
`Transfer-Encoding` ist ein Fehler, ganz gelesene Rümpfe sind begrenzt, das Lesen eines Kopfs hat eine Frist. **Kein TLS**: Lyric 5
hat keines, `https` ist ein Fehler, der auf die Option `transport` verweist; wie Script zu `https` kommt, ist offen (P73).

**Zuschnitt S10h (2026-12-24).** Nach g, weil beide sonst Natives an derselben Stelle anhängen: `isTerminal`, `size`, Farben und
`Style`, die Steuerfolgen, `TermDecoder` und `TermSession` wie Lyric 5; die Folgen und der Dekoder in Script, Natives nur für
Terminal-Frage, Größe, rohen Modus und Eingabe. Jedes Ende des Laufs stellt das Terminal wieder her.

**S10g ✔ (2026-12-24).** `std/net/http.lyrs`, Regel 51, 13 Fälle, 21 Tests; gegen Pythons `http.server` und `http.client` und gegen
`curl` in beide Richtungen geprüft. Offen: Ein Handler, der den Rumpf der Anfrage zurückströmt, verklemmt sich ab rund 1 MB
mit einem Client, der erst ganz sendet und dann liest (auch dem eigenen), bis die Fristen greifen; der Server begrenzt die
Zahl der Verbindungen nicht. `json()` gibt ein `Json`; typisiert liest S10e daraus mit `json.decode<T>(r.json())`.

**Zuschnitt S10i (2026-12-24): Der Compiler auf eigenem Stack (P4).** Gefunden bei S10g: Ein Struct mit neun Feldern, eine
Summe von 60 Gliedern in einer generischen Funktion oder 60 Klammern bringen einen Host zum Absturz, der aus einem Task
lädt; 200 Glieder oder 200 verkettete Aufrufe auch die Kommandozeile. Der Compiler läuft künftig auf einem Task mit
eigenem, großem Stack, und jede Form, die ohne Schachtelung in die Tiefe wächst, hat eine Grenze mit Diagnose. Dazu
nennt eine Verklemmung die gescheiterten Tasks, auf die niemand wartete.

**S10i ✔ (2026-12-24).** `src/stack.lyr`: Einlesen, Prüfen und Absenken laufen auf einem Task mit 512 MiB reserviertem Stack; belegt
wird nur, was ein Programm berührt. Grenzen: 128 Ebenen Schachtelung (Lyric 5s Untergrenze) und 2000 Glieder je Kette,
beide `LYS-PAR0045` mit Stelle; die Spec verlangt mindestens 128 und 1000. Zwei flache Formen, die später tief wurden
(f-Strings mit vielen Löchern, Muster mit vielen `|`), werden in Hälften verbunden. Eine Verklemmung zeigt höchstens drei
gescheiterte Tasks, auf die niemand wartete. Offen: einige sehr lange Programme übersetzen langsam (P74).

**S10h, geändert (2026-12-24).** Der Dekoder entsteht in Script, weil der von Lyric 5 bei einer Folge mit zu vielen Ziffern
panisch endet; Bytes, roher Modus und Größe kommen über die Symbole der Laufzeit. Wartezeiten sind `Duration`, ein
Abbruch wirft `Cancelled`, und eine abgelaufene Wartezeit verliert kein Byte.

**S10h ✔ (2026-12-24).** Wie geschnitten, dazu: Das Terminal gehört dem Host (Option `terminal`, sonst `Unsupported`; die Kommandozeile
gibt es immer), und jedes Ende eines Laufs stellt es an einer Stelle wieder her (`schedule` in `interp.lyr`). Ein vom Budget
angehaltener Lauf gibt es bis `resume` zurück. Regel 52 in Kapitel 12, Regel 2 in Kapitel 13. Grenzen: Ein von außen beendeter Prozess
lässt die Konsole roh; unter Windows verliert die Laufzeit von Lyric 5 Zeichen jenseits der BMP. Linux und macOS sieht erst die CI.

**S10d3 ✔ (2026-12-24).** Namen der Varianten, `variants()`, `fromName`, `reflect.module` mit Funktionen samt Wert, Attribute nach
einem Neuladen aus der laufenden Fassung; Regeln 15–21 in Kapitel 11. Fragt die neue Fassung nirgends mehr nach dem Typ, endet
`attributes()` mit `LYS-RT0007`: Einen Eintrag hat nur, wonach ein Programm fragt.

**Zuschnitt S10e (2026-12-24).** `Codable` ist ohne Import bekannt und lädt `std.codec` bei Bedarf, wie `std.iter`. `Encoder` und `Decoder` sind
Interface-Werte statt Typparameter: eine Kopie je Typ, nicht je Typ und Format. Ein fehlendes Feld bekommt seine Vorgabe
(`stars: int = 0`), wo Lyric 5 `Missing` wirft. `json.decode<T>` nimmt Text oder `Json`. Reihenfolge: codec und JSON, dann TOML,
dann das Zielprogramm „Daten" in der CI.

**S10e ✔ (2026-12-27).** `std.codec` und die Synthese von `Codable`; `decode`, `encode` und `toJson`/`toToml` für JSON und TOML; das Zielprogramm
„Daten" läuft in der CI gegen einen Server in Script. Die Adresse kommt aus `args`, denn `https` fehlt. Regeln 53 und 54 in Kapitel 12.
Dabei behoben: ein statischer Member in einer generischen Instanz bekam keine eigene Kopie, und Daten-Attribute stehen jetzt auch an
generischen Deklarationen (`LYS-SEM0067` meldet nichts mehr).

**P63, P64 und P67** gehen nach 1.x („Der Weg zur 1.0").

## SC — Slices (Plan, 2026-12-10)

Anlass und Entscheidungen: 15 (erweitert 2026-12-10), 01 S1/S4, 07 Top, 12. Reihenfolge nach
Abhängigkeit; jeder Slice schreibt seine Delta-Regel auf `lyric-spec` Branch `script` und die
Konformanzfälle (rot und grün) mit, Commit und Push je Slice, ein PR für den Meilenstein.

**Vorbedingungen (Stand 2026-12-10, nach der Freigabe durch den Maintainer).**
- **Wartefrist aufgehoben.** Die sieben Tage aus CONTRIBUTING („How to add a language feature")
  hat der Maintainer am 2026-12-10 für SC ausdrücklich außer Kraft gesetzt; die Regel selbst bleibt.
- **Toolchain: Lyric 5.0.2, das stabile Release** (seit 2026-12-14; zuerst 5.0.1; P49, erledigt). `lyric.toml` nennt
  `toolchain = "5.0.2"`, `lyric5.pin` die Version statt eines Commits, die CI holt das Archiv des
  Releases und prüft es gegen dessen `SHA256SUMS`, den C-Compiler holt `lyric toolchain install zig`
  (Anforderung A2c ist damit erfüllt). Der Baum ist portiert: `:: [I, J]` → `:: I & J`
  (`lyric fix`), `string.toBytes()` → `bytes()`, die geprüfte Arithmetik und die Bitfunktionen als
  freie Funktionen aus `std.math`, `fstringFormatted`/`fstringPadded` (jetzt intern) → `Format.format`.
  382 Tests grün im Debug-Build unter Windows; die Konformanz und die CI auf den vier Zielen
  stehen in STATUS.
- **Release-Build** (P31, P48): mit 5.0.1 neu zu messen (SC0b); bis dahin zählt der Debug-Build
  nur für die Richtigkeit.

| Slice | Inhalt | Wo | Prüfung |
|---|---|---|---|
| **SC0 Basis auf Lyric 5.0** ✔ | a die Spec: ihre Basis ist `lyric-spec` `main` bei `38ea610e`, das Release hat den Tag `v5.0.0` (17 Kapitel, +1358/−424 Zeilen; 5.0.1 ändert keine Regel). Je geänderter Regel: übernehmen (Vorgabe, 00 Z3) oder als Abweichung mit Grund in die Tabelle von 09 — darunter `:: I & J` statt `:: [I, J]`, das in 5.0 „eine davon" bedeutet und deshalb nicht still angenommen werden kann (09 Cmp). Was Script übernimmt, wandert durch Parser, `std/*.lyrs`, Tests und Konformanzfälle; `lyric-script fix` trägt die mechanischen Fälle. b der Release-Build mit 5.0.1: lyric#667/#668 (P31, P48) neu prüfen, Messpunkt 3 und der Kaltstart neu messen | `lyric-spec` (jede `Base.`-Zeile, `README`), Parser, `std/`, `tests/`, `bench/` | die Suite grün gegen die neue Basis; die Ratchets (11 Perf) gemessen |
| **SCa Ketten an Sammlungen** ✔ | je ein `extend`-Block an `T[]`, `Range<T>`, `RangeInclusive<T>`, `Set<T>`, `Deque<T>` mit `map`, `filter`, `flatMap`, `mapNotNull`, `take`, `skip`, `takeWhile`, `skipWhile`, `enumerate`, `zip`, `chunks`, `windows`, `dedup` (Ergebnis `…[]`) und den Terminatoren (`any`, `all`, `none`, `count`, `find`, `position`, `fold`, `reduce`, `sum`, `product`, `min`, `max`, `minBy`, `maxBy`, `join`, `groupBy`, `toMap`, `toSet`, `sorted`, `sortedBy`); jeder Member ruft den Adapter des Iterators und sammelt. Namen, die `T[]` schon hat (`first`, `last`, `reversed` …), bleiben, wie sie sind. `(0..n).map(f)` ist nicht mehr `LYS-SEM0012` (P24) | `std/iter.lyrs` (geladen nur, wo ein Adapter genannt wird — P21, P38), `std/collections.lyrs` für `groupBy`/`toMap`/`toSet` | je Adapter ein Fall an Liste und Range, gleiches Ergebnis wie `.iter()…toList()`; Kaltstart von `hello` unverändert (kein Adapter genannt) |
| **SCb `sortedByKey`, `words()`, `topwords`** ✔ | `sortedByKey<K :: [TotalOrder]>(key)` am Iterator und an den Sammlungen von SCa (stabil); `string.words(): WordsIter` — Stücke zwischen Unicode-Leerraum (`char.isWhitespace()`), keine leeren; `examples/targets/topwords.lyrs` durch die Fassung aus 15 C7 ersetzt | `std/iter.lyrs`, `std/prelude.lyrs` (bei `lines()`), `examples/targets` | Fälle; die CI läuft `topwords` in der neuen Form (Debug-Build, P48) |
| **SCc `"""` ohne Einrückung** (C5) ✔ | Lexer: die Einrückung der Zeile mit dem schließenden `"""` fällt aus jeder Zeile weg, ebenso das Zeilenende nach dem öffnenden und vor dem schließenden; eine weniger eingerückte, nicht leere Zeile ist ein Fehler mit Stelle; `f"""` gleich, `r"""` unverändert | `src/compiler/lexer.lyr`, `literal.lyr`, `diagnostics.toml` | Fälle rot und grün; Tabs gegen Leerzeichen gemischt ist der Fehlerfall |
| **SCd Regex** (C4) ✔ | d1 der Adapter: `std/regex.lyrs` über Lyric 5s `std.regex` (linear), `Regex.parse(text)` wirft `RegexError`, `Regex :: Pattern`, `captures(s): ?Captures` mit `c[i]`/`c["name"]` als `?string`, Kostenregel mit Test (01 S5c). d2 das Literal `re"…"`: zur Übersetzungszeit mit derselben Engine geprüft (Fehler mit Stelle im Muster), ohne Import benutzbar, lädt `std.regex` | `std/regex.lyrs`, `src/vm/native.lyr`, Lexer und Checker | Fälle; ein falsches Literal ist ein Diagnose-Code, kein Laufzeitfehler |
| **SCe `json`** ✔ | `std/json.lyrs`: `enum Json { Null, Bool, Int, Float, String, Array, Object }` mit den Literal-Protokollen (03 Lit), `json.parse(text)` wirft `JsonError` mit Zeile und Spalte, `json.format(j, indent)`, Zugriffe `j[k]`/`j[i]` → `Json` (`Null`, wenn es fehlt), `.string`/`.int`/`.float`/`.bool`/`.array`/`.object` → `?T`; Parser als Adapter über Lyric 5 mit Kostenregel. `decode`/`encode` über `Codable` bleiben S10 | `std/json.lyrs`, `src/vm/native.lyr` | Fälle; Rundlauf `format(parse(t))` |
| **SCf Befehlsliteral** (C2) ✔ | Lexer: `` $` `` … `` ` `` mit Wörtern, `"…"`/`'…'`, `{x}` allein und im Wort, den Escapes; Shell-Zeichen außerhalb von Anführungszeichen als Fehler mit Hinweis. Checker: `{x}` allein `string`, `string[]` oder `Display`, im Wort kein `string[]`; das Recht `process` am Modul; **Wert verwendet oder Anweisung** entscheidet die Ströme. Laufzeit über `Command`; `ProcessError { program, code, signal }` in `std.process`. Windows: `PATHEXT`, `.cmd`/`.bat` über `cmd.exe` mit sicherer Maskierung — fehlt es in Lyric 5, Issue dort. `rename.lyrs` in der Fassung aus 15 C7 | Lexer, Parser, Checker, `std/process.lyrs`, `src/rights.lyr` | Fälle je Regel (a)–(d) aus 15 C2; ein Kindskript als Programm (wie S7h3); ein Fall mit `.cmd` unter Windows |
| **SCg Rechte im Terminal** (01 S4, C8) ✔ | Klasse `clock`: `std.time` und `std.random.system` von `os` dorthin (`src/rights.lyr`), *standalone* freigegeben, eingebettet gesperrt wie alle. Vertrauensliste: `trust.toml` im Konfigurationsverzeichnis des Benutzers, Antworten `j`/`i`/`N`, Eintrag = kanonischer Pfad (Datei oder Ordner) + Rechte, Nachfrage nur nach dem neuen Recht, ohne Terminal läuft ein vertrautes Skript; `lyric-script trust <pfad> [--allow …]`, `--list`, `--revoke` | `src/rights.lyr`, `src/cli.lyr`, neu `src/trust.lyr` | Fälle der Kommandozeile mit einem Konfigurationsverzeichnis aus der Umgebung des Tests; `import std.time` fragt nicht |
| **SCh `main` als Kommandozeile** (C1, 07 Top) ✔ | Parser: `///`-Zeilen bleiben an der Deklaration (nur gelesen, wo `main` sie braucht; `doc` kommt in S11). Einstieg: Anweisungen, dann `main`, kein „zwei Einstiege" mehr. Aus der Signatur eine `Cli` (S7i4): Argumente, Flags, `--no-`, Optionen, `?T`, Enum-Wahl, Rest, Kurzformen `(-x)` aus dem Doc-Kommentar, Hilfe aus dessen Text; Werte über `Parse`. Reihenfolge: lesen → Hilfe/Fehler (Exit 0/2) → Rechte → Anweisungen → `main`. `examples/targets/grep.lyrs` aus 15 C7 | Parser, Checker, `src/cli.lyr`, `std/cli.lyrs` (typisierte Werte, wo sie fehlen) | Fälle der Kommandozeile: jede Parameterart, `--help` ohne Abfrage, ein unerlaubter Parametertyp als Diagnose |
| **SCi Einzeiler** (C3) ✔ | `-e` (mehrfach erlaubt, in Reihenfolge), `-n`, `-p`, `--begin`/`-B`, `--end`/`-E`, `-F`, `-`; Bindungen `line`, `fields`, `lineNo`; `std`-Module ohne Import in diesen Texten; Ausgabe des letzten Ausdrucks in `Display`- oder `Debug`-Form; Rechte für eigenen Text ohne Abfrage; der Cache nimmt den Text wie eine Quelle | `src/cli.lyr`, `src/loader.lyr`, Checker (Namensauflösung nur für diese Einstiege) | Fälle der Kommandozeile: Summe einer Spalte, `-p` mit `re"…"`, ein Name eines `std`-Moduls, den ein eigener verdeckt |
| **SCj Die eigenen Skripte** ✔ | `bench/derive.py`, `oracle.py`, `run.py`, `suite.py`, `startup/run.py`, `prepare.sh`, `prepare_suite.sh` (640 Zeilen) als `.lyrs`; CI und `bench/README.md` rufen diese; die alten Fassungen gehen. Was dabei fehlt oder sperrig ist, wird je Befund ein Slice hier oder ein offener Punkt mit Uhr — das ist der Zweck des Slices | `bench/` | gleiche Ergebnisdateien wie die Python-Fassung auf einem Lauf |
| **SCk Abschluss** ✔ | Abgleich 15 gegen den Code; ein Hinweis auf std.math bei `5.abs()`, `2.0.sqrt()`, `5.min(3)`; die zweite Meldung nach einem reservierten Wort als Muster; Kaltstart der drei Zielprogramme gemessen und in STATUS vermerkt; Tag `sc-complete` | STATUS, CHANGELOG | Austrittskriterium |

**Gebaut (2026-12-10): SCa, SCb.** Statt fünf Blöcken einer: die fünf Sammlungen sind ein internes
`__Collection` (kein Iterator ist es), und der Block steht daran — dieselbe Wirkung, eine Stelle. Die
Liste behält ihr `dedup()` (an Ort und Stelle) und ihr `join`; `sum`/`product` gelten für jedes `Num`.

**Gebaut (2026-12-14): SCe.** Der Parser ist Script, kein Adapter über Lyric 5: kein Native, und das
Budget zählt ihn wie jedes Skript; gemessen wird er mit SCj. Die Zugriffe sind Methoden (`j.int()`),
weil Script kein berechnetes Mitglied kennt; der Maintainer hat das am 2026-12-14 so entschieden, 02 schreibt `data["total"].int()` (STATUS P52).

**Gebaut (2026-12-14): SCc, SCd1.** SCc war zum größten Teil schon da (LEX0014, LEX0015); neu sind
`r"""` unverändert, die Stelle des Fehlers an seiner Zeile und die zu kurze Leerzeile als Fehler.
SCd1 ist der Adapter über Lyric 5s Pike-VM mit der Kostenregel `1 + n/32`; SCd2, das Literal, steht aus.

**Gebaut (2026-12-15): SCd2, SCg.** SCg vor SCf, weil beide Agenten sonst dieselbe Datei geschrieben
hätten; das Recht des Literals trägt SCf nach. Die Abfrage mit ihren drei Antworten ist nur über die
Entscheidungsfunktion geprüft, nicht an einem echten Terminal — von Hand nachzuholen vor SCk.

**SCk2 — was SCj gefunden hat und SC noch baut (STATUS P60–P63), in zwei Teilen:**

- **SCk2a Bibliothek und `main`** ✔ (neben SC0c, berührt den Parser nicht): `name: T[]`, das nicht der letzte
  Parameter von `main` ist, als mehrfach gegebene Option; `round(x, digits)`, `median`, `percentile`,
  `geomean` in `std.math`; `json.of(v)`; `Output.text()`; `fs.tempDir(prefix)`. Danach sind
  `bench/startup/run.lyrs` und `bench/measure.lyrs` um ihre Umwege gekürzt — das ist die Prüfung.
- **SCk2b Checker und Parser** ✔ (nach SC0c): die leere Liste an einer indizierten Stelle (P61), die drei
  irreführenden Diagnosen (P62); die mehrfach gegebene Option von `main` im Checker (`mainParam`, `valueOf`,
  `__cliOfMain`; die Hälfte in `std.cli`, `repeated` und `Args.all`, kommt mit SCk2a), danach das Zerlegen von
  `--binary` in `bench/startup/run.lyrs`; `json.of` einer `Map<string, T>` (`LYS-SEM0124` steht im Weg); der
  Hinweis auf alte Namen (SC0b) nur an Typen, die den Namen hatten (`position`, `clamp` trifft heute jeden).

`Zone.local()` unter Windows (P59) ist kein Teil davon: UTC ist dort Lyric 5s eigene Regel (12 §Zeit:
`TZ`, sonst `/etc/localtime`, sonst UTC). SCk2 steht vor SCk.

**SC0 — entschieden (2026-12-15, der Maintainer): Script folgt Lyric 5.0 (`v5.0.0`; bis 5.0.2 ändert
sich keine Regel), mit einer Ausnahme.** Grundlage ist der Abgleich der 17 Kapitel zwischen `38ea610e`
und `v5.0.0`. Die Slices:

| Slice | Inhalt | Prüfung |
|---|---|---|
| **SC0a `&`** ✔ | `:: I & J` an jeder Stelle nach `::` (Typparameter, `extend`, `struct`, `class`, `enum`, `interface`, zugeordneter Typ, `by` je Element); `:: [I, J]` und `:: I, J` abgelehnt (`LYS-PAR0066`, Hinweis auf `&`), `:: [I]` bleibt; `throws [A, B]`, `catch (e in [A, B])`, `@[A, B]` unberührt. 81 Stellen in `std/`, 32 in den Konformanzfällen, die Spec (05 Regel 1, 21) umgeschrieben | Suite grün; je Stelle ein Fall rot und grün |
| **SC0b Namen der Bibliothek** ✔ | `s.toBytes()` → `s.bytes()`; `s.matches(p)` → `s.findAll(p)`; Iterator und Sammlungen: `find(p)` → `firstWhere(p)` (der Wert), dann `position(p)` → `find(p)` (der Index), in dieser Reihenfolge; die geprüfte, sättigende, umlaufende Arithmetik und die Bitfunktionen als freie Funktionen in `std.math` über `Integer`; `pow` über `Pow`, `clamp(x, lo, hi)` frei neben `min`/`max`. **Ausnahme: `xs.indexOf(x)` bleibt an `T[]`** — `find(x)` stieße dort auf `find(p)` gleicher Stelligkeit (Abweichung in 09 Cmp); `Bytes` folgt | Suite grün; die alten Namen als Diagnose mit Hinweis |
| **SC0c Sprache** ✔ | `?T` steht, wo `?U` erwartet wird, wenn `T` für `U` steht; `if (let P = e) a else b` als Ausdruck; `++`/`--` nur an `int` (auf `float` `LYS-SEM0003`); `x[^n]` an jedem Typ mit `Index<int>` und `Length` (`Length` im Prelude; die Abweichung in 08 Regel 4 entfällt); Zahlen mit `__` oder `_` am Ende abgelehnt (`LYS-LEX0005`); der Sprung aus `defer` trägt Lyric 5s Nummer (`LYS-SEM0904` → `LYS-SEM0236`, die Abweichung in 06 entfällt) | Fälle je Regel |
| **SC0d Importe** ✔ | `import` im Block (gilt für den Block), gruppierte Importe `import std { io { println }, fs as f }`, `self.` für das eigene Paket (mit Manifest) | Fälle je Form, mit Rechten: ein Import im Block fragt wie einer oben |
| **SC0e Nachträge** ✔ (ohne die Reichweite der `extend`-Blöcke: SC0g) | zwei Teile, die Bibliothek und die Regeln: `BigInt :: Pow`; die Natives `__int_bits`, `__int_rotate` und der tote Rest von `__bytesAt` weg; `assertPanics`, `Instant.ofEpochMillis`, die neuen Mitglieder von `string`, die Script tragen kann (`repeat`, `findFrom`, `firstOf`, `rsplitOnce`, `isAscii`, `equalsIgnoreCase`, `compareIgnoreCase`; `substring`/`charAt` nicht — 03 Str). Je ein Fall für die Regeln, bei denen offen ist, ob Script sie schon erfüllt: Methode ohne Aufruf als Wert (03 §8.4, 10 §1.5), `I.m(this, …)` als Vorgabe (05 §3.1), `LYS-SEM0089` qualifiziert, Reichweite von `extend`-Blöcken über Importketten (04 §3.9a), `_` mehrfach in einer Parameterliste, ungenutzter Import mit Block; was abweicht, wird gebaut | Fälle |
| **SC0g Reichweite der `extend`-Blöcke** ✔ | die Methoden eines Blocks ohne Konformanz erreichen die Module, die seines importieren, unmittelbar oder über `pub import` (04 §3.9a, §4.3); Konformanzen gelten im ganzen Programm; was das Prelude nennt, gilt überall; zwei gleiche Methoden zweier Module werden am Aufruf verweigert, den beide erreichen (`LYS-SEM0235`); ein Import, dessen Block gerufen wird, ist benutzt | Fälle |
| **SC0f Basis** ✔ (die Release-Messung wartet auf lyric#667) | jede `Base.`-Zeile der Spec auf `v5.0.0`; 16 nennt die neuen Nummern; die Abweichungstabellen bereinigt. Der Release-Build mit 5.0.2 (P31, P48) neu geprüft, Messpunkt 3 und der Kaltstart neu gemessen | Suite grün gegen die neue Basis |
| **SC0h Lücken des Abgleichs** ✔ | was SC0f fand und Design 09 Cmp oder Lyric 5.0 entscheidet: generische Aliase; `{ (k, v) => … }` am Block; `mut fn` an Klassen ohne Wirkung, `StringView` als Alias; jede abgelehnte Lyric-5-Form mit Hinweis; `LYS-SEM0078`, `LYS-SEM0202`, `LYS-PAR0060`; zwei Grenzen eines generischen Interfaces; der Text des Deadlocks mit seinen Rahmen; `-h` nach einem Verb | Fälle |

Nicht betroffen, weil Script dort abweicht oder es das nicht hat: Rückgabetyp aus dem Rumpf (09 Ret),
Bindung ohne Typ (03 Leer), `module;`, `@ForbidImport`, `throws` in Funktionstypen, Makros, `unsafe`,
das ABI, die Bauwerkzeuge. Reihenfolge: SC0a → SC0b → SC0c → SC0d → SC0e → SC0g → SC0f → SC0h, jeweils allein am Parser
und am Checker.

**Abhängigkeiten in SC:** SC0 steht neben den anderen und schließt vor SCk (seine Entscheidungen
je Abweichung trifft der Maintainer); SCa → SCb; SCd → (`-p`-Fall in SCi); SCe → SCj; SCf → SCg (das Recht vom
Literal in der Abfrage) → SCh (Hilfe vor der Abfrage) → SCi; SCj zuletzt vor SCk. SCc steht frei.

**Was SC für später ändert:** S8 baut seine Rechte auf SCg (Bereiche, Host-Tags, Budget bleiben
dort); S10 verliert `regex` und das `Json`-Enum; S11 findet `///` schon im Parser vor; S12 baut
das REPL auf dem Weg von SCi (Ausgabe des letzten Ausdrucks, `std` ohne Import).

**Austrittskriterium:** `topwords`, `rename` und `grep` laufen in der Form von 15 C7 in der CI auf
allen Tier-1-Zielen, jedes mit den Rechten, die es importiert; kein Skript in `bench/` ist Python
oder Bash; ein vertrautes Skript läuft in einer Pipe ohne `--allow`.

## Kurzname `lys` (2026-11-24)

Der Maintainer schreibt `lyric-script …` zu oft; das Binary bekommt einen zweiten Namen.

| Frage | Entscheidung |
|---|---|
| Name | **`lys`**, passend zum Präfix der Diagnosen (`LYS-…`); kein verbreitetes Kommando dieses Namens bekannt — vor dem Bau gegen Homebrew, Debian und winget geprüft. |
| Mechanismus | **Ein Binary, zwei Namen**; das Programm liest `argv[0]` nicht. Linux und macOS: `lys` im Archiv als Link auf `lyric-script`. Windows: `lys.exe` als Kopie im Archiv, als Hardlink, wo `toolchain` installiert. |
| Kanonisch | **`lyric-script`** bleibt der Name in Hilfe, Meldungen, Doku und Shebangs veröffentlichter Skripte; `lys` steht in einer Zeile des README und im Guide-Kapitel zur Installation. |
| Uhr | **S13** (Archive je Tier-1, `toolchain`); die Prüfung: `lys --version` gleich `lyric-script --version` auf jedem Ziel in der CI. |
| Manifest | **Nur der Befehl bekommt den Kurznamen.** Das Manifest bleibt `lyric-script.toml` (07 Man), der Lock `lyric-script.lock`; kein `lys.toml`. Der Kurzname spart Tipparbeit, und ein Manifest tippt man nicht: `init` legt es an, die Werkzeuge suchen es. |

Verworfen: `lyrs` (liest sich als Dateityp, gleich der Endung); `lyric script …` als Unterbefehl
nach dem Muster von git und cargo (länger als heute, braucht ein Feature in Lyric 5); `lsc`
(LiveScript, zu nah an `ls`); ein `lys.cmd`-Shim unter Windows (Ctrl-C fragt „Batchvorgang
abbrechen?“). `lys.toml` als zweiter Manifestname: jedes Werkzeug (Suche nach oben, Editor, LSP,
CI-Vorlagen) müsste beide kennen, und ein Verzeichnis mit beiden bräuchte eine eigene
Fehlerregel — Denos `deno.json`/`deno.jsonc` zeigt die Reibung; Cargo, npm und Lyric 5 kennen je
einen Namen. `lys.toml` als einziger Name: dann stünde der Kurzname im Dateisystem, während Hilfe
und Doku `lyric-script` sagen, und neben `lyric.toml` sagt `lyric-script.toml`, wozu es gehört.
