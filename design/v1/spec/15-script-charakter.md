# 15 — Script-Charakter

Entschieden 2026-11-18 (Maintainer, im Gespräch; die vier Gabelungen im Fragedialog, der Rest nach
Empfehlung). Anlass: Script war bis S7 vor allem Lyric mit weniger Zeremonie — kein `;`, zwei
Zahltypen, kein `throws`, Code auf oberster Ebene, erschlossene Rückgaben, `it`, Abhängigkeiten im
Kopf. Das ist Komfort, keine eigene Identität. Ziel dieser Runde: Script soll sich für schnelle
Arbeit lohnen wie Python, als Lyric erkennbar bleiben und eine eigene Sprache sein — nicht „Lyric
ohne Semikolons".

**Erweitert 2026-12-10** (Maintainer, nach einer Durchsicht des Plans auf Benutzbarkeit als
Skriptsprache; alle sechs Empfehlungen angenommen): C1–C3 präzisiert, C6–C9 neu, die Uhren von C1–C5
neu gestellt. Was sich an älteren Entscheidungen ändert, steht dort mit Datum (01 S4, 07 Top, 12).

Leitgedanke: Pythons Script-Gefühl kommt nicht aus seiner Syntax, sondern aus drei Dingen — der Weg
von der Idee zum Lauf ist null Schritte lang; Text, Dateien und Prozesse gehen in einer Zeile; man
probiert interaktiv. Wo Script dabei die statischen Typen einsetzen kann, soll es Python
**übertreffen**, nicht nachahmen.

## Ausgangslage (belegt, S7)

| Gebiet | Stand | Lücke |
|---|---|---|
| Argumente | `args` (Prelude), `std.cli` mit Builder (S7i4) | ein kleines Werkzeug schreibt ein Dutzend Zeilen, bevor es arbeitet |
| Prozesse | `Command { program, args }.output()` (S7h3) | jede Automatisierung beginnt mit einem Struct und `.stdout` |
| Einzeiler | keiner; das REPL ist entschieden (12 Repl), noch nicht gebaut | kein `-e`, kein Zeilenmodus |
| Text | `Pattern` für `string`, `char`, Prädikate (S7e1); Regex in S10 als Adapter | kein Regex im Sprachkern; Muster erst zur Laufzeit geprüft |
| Mehrzeilige Strings | `"""…"""`, `r"""…"""` | die Einrückung des Codes landet im Text |

Dazu aus der Durchsicht vom 2026-12-10 (belegt am Stand S7):

| Gebiet | Stand | Lücke |
|---|---|---|
| Listen und Ketten | Adapter nur an Iteratoren: `xs.iter().map(f).toList()`; `(0..n).map(f)` abgelehnt (P24); `sortedBy` nimmt einen Vergleich (S7c6c2) | das Zielprogramm aus 02 läuft nur umgeschrieben: `examples/targets/topwords.lyrs` braucht `split((c: char) => c.isWhitespace())`, einen Vergleich mit `totalCompare` und `.iter().take(10)`, wo 02 `words()`, `sortedBy { -it.1 }` und `take(10)` schreibt |
| Rechte im Terminal | Abfrage vor jedem Lauf, ohne Terminal ein Fehler, keine Vertrauensliste (01 S4); `std.time` verlangt `os` (`src/rights.lyr`) | ein Skript mit `std.fs` fragt bei jedem Start; in einer Pipe, unter cron und mit `-n` gibt es nur `--allow`; wer die Uhr liest, wird gefragt — das erzieht zu `-A` |
| Reihenfolge | C1–C5, `json`, `regex`, `-e` in S10–S12, nach Einbettung (S8) und Hot-Reload (S9) | die Hauptrolle (00 Z1: Terminal-Skripte zuerst) bekommt ihre Merkmale zuletzt |

## Entscheidungen

| # | Frage | Entscheidung |
|---|---|---|
| C1 | Argumente eines Skripts | **Die Signatur von `main` ist die Kommandozeile.** Hat das Einstiegsskript `fn main(…)` mit Parametern, liest die Laufzeit die Argumente nach ihr: ein Parameter ohne Default ist ein Argument (in Reihenfolge); `bool` ein Flag `--name` (Default `false`); einer mit Default eine Option `--name wert`; ein letzter `string[]` der Rest. Namen werden zu Kebab-Case (`dryRun` → `--dry-run`). Erlaubte Typen: `string`, `int`, `float`, `bool`, `char`, Enums ohne Nutzlast (ihre Varianten als Wahl, in Kebab-Case), `?T` davon, `string[]` als Rest. Die **Hilfe kommt aus dem Doc-Kommentar**: die erste Zeile über `main` ist die Beschreibung, `/// name: Text` je Parameter. `--help`, Fehler und Exit 2 wie `std.cli` (12 Regel 36) — die Signatur **erzeugt eine `Cli`-Deklaration**, es bleibt ein Mechanismus. Ein `main` ohne Parameter bleibt, was es ist. *Präzisiert 2026-12-10:* **(a) Reihenfolge** — übersetzen; die Kommandozeile gegen die Signatur lesen (`--help` gibt die Hilfe aus und endet mit 0, ein Fehler mit 2 — **nichts läuft, nach Rechten wird nicht gefragt**); Rechte (01 S4); Globale und Anweisungen des Einstiegs (07 Top); `main` mit den gelesenen Werten. **(b) `?T`** ist eine Option `--name wert` ohne Default (`null`, wenn sie fehlt); ein optionales Argument ohne Namen gibt es in der Signatur nicht (der Rest `string[]` oder `std.cli`). **(c) `bool` mit Default `true`** ist das Flag `--no-name`. **(d) Kurzformen** stehen im Doc-Kommentar: `/// verbose (-v): Text`; ein Buchstabe doppelt ist ein Fehler, eine `///`-Zeile für einen Namen, den `main` nicht hat, eine Warnung. **(e)** Anweisungen und `fn main` im selben Einstieg sind kein Fehler mehr — 07 Top ist geändert. *Nachtrag 2026-12-17 (SCk2b):* eine Liste, die nicht der letzte Parameter ist, ist eine Option, die mehrfach stehen darf (`tag: string[]` → `--tag a --tag b`); eine Option ohne Default, die da sein muss, gibt es nicht. |
| C2 | Prozesse im Code | **Befehlsliteral `` $`git log --oneline {branch}` ``.** Der Text wird an Leerraum in Wörter geteilt, **jedes `{x}` ist genau ein Argument** (ein `string[]` mehrere) — keine Shell, keine Injection. Ergebnis: die **Standardausgabe als `string`**, ohne das letzte Zeilenende. **Ein Exit-Code ≠ 0 wirft** `ProcessError` (wie zx, `set -e`); wer den Status braucht, fängt ihn. Das Literal verlangt das Recht `process` wie ein Import von `std.process` (01 S1) — der Checker vermerkt es am Modul. Für Pipes, Umleitungen und Streams bleibt `Command` der Weg. *Präzisiert 2026-12-10:* **(a) Wörter** — `"…"` und `'…'` fassen Text mit Leerraum zu einem Wort (`` $`git commit -m "fix bug"` `` hat drei Argumente); darin interpoliert `{x}` in das Wort, `\"`, `\'`, `\{` und `\\` stehen für sich selbst. Ein `{x}`, das an Text grenzt (`--out={path}`), gehört zu dessen Wort und muss ein `string` sein (oder `Display`); ein `string[]` steht allein. **(b) Shell-Zeichen** — `\|`, `&`, `;`, `<`, `>`, `*`, `?`, `~` und `$` außerhalb von Anführungszeichen sind ein **Übersetzungsfehler mit Hinweis** (`fs.glob`, `os.env`, `os.homeDir`, `Command`), statt still als Argument durchzugehen. **(c) Ströme** — wird der Wert verwendet, ist die Standardausgabe gefangen, **die Fehlerausgabe und die Eingabe sind die des Skripts**; steht das Literal als **Anweisung** (der Wert wird nicht verwendet — der Checker weiß es), laufen alle drei Ströme durch: `` $`npm install` `` zeigt, was es tut. Damit ist der Fehler `ProcessError { program, code: ?int, signal: ?Signal }`, ohne gefangenen Text; wer `stderr` als Wert braucht, nimmt `Command.output()`. Eingebettet bestimmt der Host die Ströme (Vorgabe: keine). **(d) Windows** — das Programm wird über `PATH` und `PATHEXT` gefunden (`npm` ist `npm.cmd`); eine `.cmd`/`.bat`-Datei startet über `cmd.exe /d /s /c` mit nach dessen Regeln maskierten Argumenten, und ein Argument, das sich nicht sicher maskieren lässt, wirft `IoError { kind = .InvalidInput }` (BatBadBut, CVE-2024-24576). Das gilt für `Command` genauso; fehlt es in Lyric 5s `std.process`, ist es ein Befund für Lyric 5 (14 Regeln). |
| C3 | Einzeiler und Probieren | **`lyric-script -e 'code'`** läuft `code` als Skript; **`-n`** legt eine Schleife über die Zeilen der Standardeingabe darum, `line` gebunden; **`-p`** gibt `line` nach jedem Durchlauf aus (Perl, Ruby). Bei `-e`/`-n`/`-p` und im REPL wird **der Wert eines letzten Ausdrucks ausgegeben**, der nicht `void` ist. Reines Werkzeug: die Sprache bleibt gleich. *Präzisiert 2026-12-10:* **(a) Anfang und Ende** — `--begin 'code'` (`-B`) läuft vor der Schleife, `--end 'code'` (`-E`) nach ihr; was `--begin` deklariert, sehen Schleife und Ende (`-B 'var s = 0' -ne 's += int.parse(fields[1])' -E 'println(s)'`). **(b) Bindungen der Schleife** — `line` (ohne Zeilenende; unter `-p` ein `var`), `fields: string[]` (`line.words()`, mit `-F trenner` `line.split(trenner)`; nur berechnet, wenn der Code den Namen nennt) und `lineNo` (ab 1). **(c) `std` ohne Import** — in `-e`, `--begin`, `--end` und im REPL löst sich ein unbekannter Name, der das letzte Segment eines `std`-Moduls ist (`fs`, `path`, `os`, `process`, `json`, `http` …), wie nach `import std.…` auf (`fs.readText(p)`); ein eigener Name gewinnt. Die Rechte folgen daraus wie aus dem Import — sie bleiben beim Übersetzen bekannt (01 S1). **(d) Form der Ausgabe** — ein `string` und jeder `Display`-Wert in der `Display`-Form (eine Pipe bekommt Text, keine Anführungszeichen), alles andere in der `Debug`-Form; das REPL zeigt Wert und Typ (12 Repl). **(e) Rechte** — Code aus `-e`, `--begin`, `--end` hat der Nutzer selbst geschrieben: er läuft mit den Rechten, die er importiert, **ohne Abfrage** (01 S4, geändert). **(f) `lyric-script -`** liest das Skript von der Standardeingabe; es gilt als fremd (Rechte nur über `--allow`/`-A`). **(g)** `-e` braucht das REPL nicht: es ist ein Lauf mit dem Text als Einstieg. |
| C4 | Regex | **Literal `re"\d+(\.\d+)?"`**, zur Übersetzungszeit geprüft (ein Fehler ist ein Diagnose-Code mit Stelle), in linearer Zeit (12 Strings). Es **erfüllt das bestehende `Pattern`-Interface**: `s.contains(re"…")`, `s.split(re"\s+")`, `s.replace(re"…", "x")`, `s.find(re"…")` — kein neuer Operator. Gruppen über `re"…".captures(s): ?Captures` (`c[1]`, `c["name"]`). `Regex.parse(text)` für Muster zur Laufzeit wirft. |
| C5 | Mehrzeilige Strings | **`"""…"""` (und `f"""…"""`) verlieren die gemeinsame Einrückung** ihrer Zeilen und die Zeilenenden direkt nach `"""` und vor dem schließenden `"""`; die Einrückung des schließenden `"""` bestimmt, was wegfällt (Swift). Eine Zeile, die weniger eingerückt ist, ist ein Fehler. `r"""…"""` bleibt roh. |
| C6 | Ketten an Sammlungen | **Die Adapter von `std.iter` stehen an den Sammlungen der Standardbibliothek direkt — `T[]`, `Range`, `RangeInclusive`, `Set`, `Deque` — und liefern dort eine Liste; an einem `Iterator` bleiben sie faul** (Kotlin: `Iterable` gegen `Sequence`). Je Sammlung ein `extend`-Block, dessen Member den Adapter des Iterators rufen und sammeln (`this.iter().map(f).toList()`); ein Block über alle `Iterable` ginge nicht, weil jeder Iterator selbst ein `Iterable` ist (05 §13 Regel 8) und es keine Spezialisierung gibt (03) — ein eigener `Iterable`-Typ schreibt `.iter()`. `xs.map { it * 2 }`, `xs.filter { … }.take(3)`, `(0..n).map { … }`, `counts.entries().sortedByKey { -it.1 }` gehen ohne `.iter()` und ohne `.toList()`; wer die Zwischenlisten nicht will, schreibt `.iter()` davor. Gemeint sind `map`, `filter`, `flatMap`, `mapNotNull`, `take`, `skip`, `takeWhile`, `skipWhile`, `enumerate`, `zip`, `chunks`, `windows`, `dedup`; die Terminatoren (`any`, `all`, `count`, `find`, `fold`, `sum`, `min`, `max`, `minBy`, `maxBy`, `join`, `groupBy`, `toMap`, `toSet`, `sorted`, `sortedBy` …) ebenso, sie liefern, was sie am Iterator liefern. Neu: **`sortedByKey(key)`** an diesen Sammlungen und am Iterator, neben dem bestehenden `sortByKey` der Liste (`sortedBy` bleibt Lyric 5s Vergleichsform); **`string.words()`** — die Stücke zwischen Unicode-Leerraum, ohne leere, als Iterator wie `lines()`. `Map.entries()`, `keys()`, `values()` bleiben Iteratoren. Löst P24 (ein Range bleibt ein `Iterable` und bekommt die Adapter) und ersetzt die Notiz von S7c6c2 („`xs.iter().map(f)` ist der Weg"). Geladen wird `std.iter` weiter nur, wo ein Programm einen Adapter nennt (P21, P38). *Ausnahme:* `dedup()` an `T[]` ist Lyric 5s Methode der Liste, die an Ort und Stelle ändert und nichts liefert; die neue Liste gibt `xs.iter().dedup().toList()`. |
| C7 | Zielprogramme als Abnahme | **Die Programme des Leitbilds (02) stehen in der unten festgehaltenen Form in `examples/targets` und laufen in der CI; passt eines nicht, ändert sich die Bibliothek, nicht das Programm.** Abweichen darf der Text nur in Namen, die ein Bereich entschieden hat (`toLower()`, `readDir`, `sortedByKey`). Die Fassungen von S7k2 (mit `split`-Prädikat, Vergleichslambda und `.iter()`) werden ersetzt. |
| C8 | Rechte im Terminal | **Vertrauensliste, vertrauter `-e`-Code, Uhr und Zufall frei** — entschieden in 01 S4 und S1 (geändert 2026-12-10); hier nur genannt, weil es zum Weg „Idee → Lauf" gehört. |
| C9 | Wann | **Ein eigener Meilenstein `SC` direkt nach S7**, vor Sicherheit und Einbettung (S8): C1–C8, dazu aus S10 vorgezogen die Adapter `regex` und `json` (das `Json`-Enum mit `parse` und `format`; `Codable` bleibt S10). Austrittskriterium: die Zielprogramme (C7) und die Skripte des eigenen Repos (`bench/*.py`, `bench/*.sh`, 640 Zeilen) laufen als `.lyrs`. Schnitt in 14. |

### Die Zielprogramme in der Abnahmeform (C7)

Terminal-Werkzeug (`examples/targets/topwords.lyrs`):

```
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

Automatisierung (`examples/targets/rename.lyrs`):

```
#!/usr/bin/env lyric-script
import std.fs { readDir, rename }
import std.path { join }

fn slug(name: string) = name.toLower().replace(" ", "-")

let folder = args.first() ?? "photos"
for (file in readDir(folder)) {
    let name = slug(file.name)
    if (name != file.name) {
        rename(file.path, join(folder, name))
        println(f"{file.name} -> {name}")
    }
}
let status = try? $`git status --short`
println(status ?? "kein git")
```

Gleiche Häufigkeiten bleiben in der Reihenfolge des ersten Vorkommens (die Sortierung ist stabil, die
Map hält die Einfügereihenfolge, 01 S8) — die Ausgabe ist bestimmt, ohne zweiten Schlüssel. „Daten"
(JSON über HTTP) und „Mod" folgen mit S10 und S8 nach derselben Regel.

Ein Werkzeug mit Argumenten in der Form von C1, als dritter Fall der Abnahme (`examples/targets/grep.lyrs`):

```
#!/usr/bin/env lyric-script
import std.fs { lines }

/// Zeigt die Zeilen der Dateien, auf die das Muster passt.
/// pattern: wonach gesucht wird
/// ignoreCase (-i): Groß- und Kleinschreibung nicht unterscheiden
/// max (-m): höchstens so viele Treffer je Datei
/// files: die Dateien
fn main(pattern: string, ignoreCase: bool, max: ?int, files: string[]) {
    let needle = if (ignoreCase) pattern.toLower() else pattern
    for (path in files) {
        var hits = 0
        for ((n, line) in lines(path).enumerate()) {
            let hay = if (ignoreCase) line.toLower() else line
            if (hay.contains(needle)) {
                println(f"{path}:{n + 1}: {line}")
                hits += 1
                if (hits == (max ?? int.max)) {
                    break
                }
            }
        }
    }
}
```

## Abweichungen von Lyric 5 (Nachtrag zur Tabelle in 09)

| Gebiet | Lyric 5 | Lyric-Script | Quelle |
|---|---|---|---|
| Argumente | `std.cli`-Paket (Ring) | `main`-Signatur → Kommandozeile | C1 |
| Prozesse | `std.process` | dazu das Befehlsliteral `` $`…` `` | C2 |
| Werkzeug | kein REPL in 5.0 | `-e`, `-n`, `-p`, REPL mit Ausgabe des letzten Ausdrucks | C3 |
| Regex | `std.regex` | Literal `re"…"`, geprüft beim Übersetzen, als `Pattern` | C4 |
| Strings | `"""` ohne Einrückungsregel | gemeinsame Einrückung fällt weg | C5 |
| Adapter | nur an Iteratoren, faul (10 B6) | dazu an `T[]`, Ranges, `Set`, `Deque`, mit einer Liste als Ergebnis; `sortedByKey`; `string.words()` | C6 |
| Ranges | `Range<T>` ist sein eigener Iterator | ein `Iterable` (P24), die Adapter direkt daran | C6 |
| Rechte der Uhr | — (keine Rechte) | eigene Klasse `clock`, *standalone* frei | C8, 01 |

## Begründung

**Signatur als Kommandozeile (C1).** Hier schlagen die Typen Python: was typer und Swift
ArgumentParser mit Dekoratoren oder Property Wrappers erreichen, ergibt sich aus der Signatur, die
der Autor ohnehin schreibt — mit Prüfung, Hilfe und Exit-Code. Dass sie eine `Cli`-Deklaration
erzeugt, hält Regel 2 (ein Mechanismus): wer mehr braucht (Unterbefehle, Kurzformen), schreibt
`std.cli` aus. Der Doc-Kommentar als Hilfe vermeidet ein neues Sprachmittel und dokumentiert
zugleich.

**Befehlsliteral (C2).** Automatisierung ist die zweite Zielrolle (02); dort ist ein Prozess die
häufigste Zeile. Bash ist kurz und gefährlich (Wortteilung, Injection), `Command` sicher und lang;
zx zeigt, dass beides geht: ein Literal, das Interpolation als Argumente behandelt. Werfen bei Exit
≠ 0 folgt dem Grundsatz von 02 K2 — ein unbehandelter Fehler beendet das Skript mit Meldung —,
statt still mit falscher Ausgabe weiterzulaufen.

**Einzeiler (C3).** Kostet die Sprache nichts und bringt viel: `-n`/`-p` sind das, wofür man heute
awk oder Perl öffnet.

**Regex über Pattern (C4).** Ein geprüftes Literal ist etwas, das Python nicht hat (dort ist ein
Regex ein String, der zur Laufzeit scheitert). Über `Pattern` fügt es sich in die Methoden, die es
schon gibt — kein zweiter Weg, keine neue Syntax außer dem Präfix, das `r""` und `b""` schon haben.

**Einrückung in Strings (C5).** Klein, aber man spürt es bei jedem Template und jeder Hilfe; die
Swift-Regel ist eindeutig und braucht keinen Methodenaufruf (`trimIndent`).

**Ketten an Sammlungen (C6).** Die Kette ist Scripts Antwort auf Pythons Comprehension (02 D);
dann darf sie nicht drei Wörter Zeremonie tragen (`.iter()` … `.toList()`), die Python nicht hat.
S7c6c2 hat die Listen-Methoden mit Regel 2 abgelehnt — „ein zweiter Weg". Es ist derselbe
Mechanismus an zwei Empfängern mit einer Regel, die man am Empfänger abliest (Sammlung → Liste,
Iterator → faul); Kotlin lebt seit jeher damit, und die Kosten der Zwischenlisten trägt, wer sie
nicht abwählt. `sortedByKey` statt einer geänderten Bedeutung von `sortedBy` hält Lyric 5s Namen:
übertragener Code bedeutet dasselbe (09 Cmp).

**Zielprogramme als Abnahme (C7).** S7 hat seine Zielprogramme der Bibliothek angepasst und das
Austrittskriterium trotzdem erfüllt; so misst das Kriterium nichts. Der Text des Leitbilds ist das
Maß, an dem die Bibliothek scheitern darf.

**Ein eigener Meilenstein, früher (C9).** Die Abhängigkeiten, die C1 und C3 nach S11 und S12
stellten, tragen nicht: `-e` ist ein Lauf mit einem Text als Einstieg und braucht kein REPL, C1
braucht die `///`-Zeilen über `main`, nicht das Werkzeug `doc`. Sandbox und Reload dienen den Rollen
a und d (00 Z1); Rolle b steht vorn und bekommt ihre Merkmale zuerst. Die eigenen Skripte des Repos
in Script zu schreiben ist die billigste ehrliche Probe — sie sind heute Python und Bash.

## Verworfene Alternativen

| Option | Warum nicht |
|---|---|
| Einrückung statt Klammern | Nicht mehr als Lyric erkennbar; F1 entschied die Kotlin-Form mit Begründung. |
| List Comprehensions `[x*2 for x in xs if …]` | Zweiter Mechanismus neben `map`/`filter`/`it` (Regel 2). |
| Optionale Parametertypen | Gäbe den Vorteil auf, der Script von Python unterscheidet; bleibt Tür (02 T2). |
| `sh"…"` / nackte Backticks (C2) | `sh` verspricht eine Shell, die es nicht gibt; Backticks allein sind leicht zu übersehen. |
| Ergebnis statt Fehler bei Exit ≠ 0 (C2) | Jede Zeile bräuchte `.stdout` und eine Prüfung; Fehler gingen still verloren. |
| Operator `=~` (C4) | Zweiter Weg neben `Pattern`. |
| `@Help`-Attribut (C1) | Laut in der Signatur; ein neues Art-2-Attribut für Text, den der Doc-Kommentar schon trägt. |
| `/…/` als Regex | Mehrdeutig mit der Division. |
| Listen-Methoden als eigene, zweite Implementierung (C6) | Zwei Sätze Code für eine Bedeutung; die Blöcke der Sammlungen rufen die Adapter und sammeln. |
| Ein Block über alle `Iterable` (C6) | Trifft auch jeden Iterator (05 §13 Regel 8): zwei Member eines Namens, ohne Spezialisierung nicht zu entscheiden. |
| `sortedBy` nimmt den Schlüssel, der Vergleich heißt `sortedWith` (Kotlin; C6) | Derselbe Name mit anderer Bedeutung als in Lyric 5 (09 Cmp). |
| `split()` ohne Argument neben `words()` (C6) | Zwei Namen für eine Sache (Regel 2). |
| `retain` neben `removeWhere` (02 Mod-Beispiel; C6) | Zwei Namen für eine Sache; das Beispiel in 02 ist Veranschaulichung, es heißt `removeWhere { it.hp <= 0 }`. |
| Zwei Literalformen, eine fängt, eine reicht durch (C2) | Die Stellung sagt es schon; `let out = …` gegen eine Anweisung liest jeder richtig. |
| `stderr` im Fehler gefangen (C2, erste Fassung) | Ein langer Lauf bleibt stumm; die Meldung des Programms gehört dem Nutzer sofort. |
| Shell-Zeichen still durchreichen (C2) | `` $`ls *.txt` `` sucht eine Datei namens `*.txt`; der Fehler käme vom falschen Programm. |
| Automatische Kurzformen aus dem ersten Buchstaben (C1) | Ein neuer Parameter ändert die Kommandozeile eines anderen. |
| `BEGIN { }`/`END { }` als Blöcke im `-e`-Text (C3) | Neue Syntax nur für ein Werkzeug; zwei Optionen leisten dasselbe. |
| Alle Rechte für `-e` ohne Importe (C3) | Rechte ohne Herkunft; die Ableitung aus den Namen bleibt (01 S1). |

## Uhren

Neu gestellt 2026-12-10 (C9); die erste Fassung verteilte C1–C5 auf S10, S11 und S12.

| # | Meilenstein | Warum dort |
|---|---|---|
| C5 | **SC** | Lexer-Regel; klein, braucht nichts anderes |
| C6 | **SC** | Blöcke der Sammlungen in `std/iter.lyrs`; die Zielprogramme brauchen sie |
| C4 | **SC**, mit dem vorgezogenen Adapter `regex` | das Literal braucht die Engine |
| C2 | **SC**, über `std.process` (S7h3) | `ProcessError`, das Recht vom Literal, `Command` darunter |
| C1 | **SC**, über `std.cli` (S7i4) | braucht `///` über `main` im Parser, nicht `doc` |
| C3 | **SC** (`-e`, `-n`, `-p`, `-`); das REPL bleibt **S12** und teilt den Weg | ein Lauf mit einem Text als Einstieg |
| C8 | **SC** | die Abfrage steht seit S5; Vertrauensliste und Klasse `clock` ändern sie |
| C7 | **SC** (Terminal-Werkzeug, Automatisierung, `grep`); „Mod" mit S8, „Daten" mit S10 | Austrittskriterium |
