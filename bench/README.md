# Messpunkt 1: Durchsatz der Lyric-Script-VM gegen die Lyric-4.6-VM

> **Messpunkt 3** (S7k, 2026-11-09), die Bench-Suite aus Script-Quelltext: [unten](#messpunkt-3-die-bench-suite-aus-script-quelltext).
> Der Ratchet ≥ 5× **hält** (5,18× und 5,13×).
>
> **Messpunkt 4** (S8, 2026-11-24), eingebettet: [unten](#messpunkt-4-eingebettet). Beide Ziele
> **halten** — nachdem die erste Messung zeigte, dass jede Instanz ihren eigenen Code trug.
>
> **Messpunkt 5** (S10k, 2026-12-28), Release mit Lyric 5.1.1: [unten](#messpunkt-5-s10k). Auf der belasteten
> Maschine ist nur die Größe der Instanz belegt; der Aufruf aus C liegt unter dieser Last über seiner Grenze.
>
> **Messpunkt 6** (S15, 2026-12-29), dieselben Grenzen auf ruhiger Maschine: [unten](#messpunkt-6-s15). Eingebettet
> **halten** alle; der Start der Kommandozeile **verfehlt** auf Windows beide, kalt knapp.

Status: **gemessen und entschieden** (2026-10-28). Die Zahlen hier; die Entscheidung in
design/v1/spec/11 (Offen) und 14 (S1): V3 bleibt A', kein Neuzuschnitt (verfehlt um weniger als
2×), der Aufrufpfad ist der erste Hebel vor Messpunkt 3.

**Kurz:** Script ist **3,2–3,5× (fib), 6,0× (loop), 4,0–4,2× (objects)** schneller als die
4.6-VM (Profil release, Wandzeit des ganzen Prozesses), geometrisches Mittel **4,3×** (ohne
Startkosten 3,8–3,9×). Der Ratchet ≥ 5× hält nur für `loop`; `fib` und `objects` verfehlen ihn,
keiner um mehr als 2× (alle ≥ 2,5×; `fib` ohne Startkosten mit 2,7× am knappsten). Kontrolle:
alle 216 Läufe (189 gezählte, 27 Aufwärmläufe) liefern das Orakel. lyric#610 (A4) ist **offen**.

## Frage

Wie schnell führt die neue VM (`src/vm/interp.lyr`, Lyric 5 → C → `zig cc`, Profil `release`)
handgeschriebenen Bytecode aus — gegen die Lyric-4.6-VM (C#/.NET, Interpreter), dieselben
Programme, dieselbe Maschine, dasselbe OS (WSL2)? Hält der Ratchet **Script ≥ 5× 4.6**?

## Erwartungen (vor dem ersten Lauf geschrieben, 2026-10-28 17:31, unverändert)

Grundlage: die Dispatch-Sonde (`design/v1/probes/dispatch/`): eine schlanke Lyric-5-Register-VM
(P1, nur `uint64`-Register, `match` über `uint8`) 1,3 ns/Befehl, die 4.6-VM 7,6–11,4 ns/Befehl
und 2–3,5× mehr Befehle je Quellschleife → 19–25× je Durchlauf; die Werte-Sonde: +2,4 ns je
Speicherung eines Interface-Werts (A4, lyric#610). Die echte VM ist schwerer als P1: `Op` als
Enum, Register über `bs + a`, geprüfte Arithmetik über `checked*` (Optional), zwei
Registerdateien, `HeapRef`-Interface-Werte (16 Byte) mit Schreibbarriere, Frames in einer
`List<CallFrame>`, `new` = drei GC-Objekte (Objekt + zwei Felder-Arrays).

| Programm | Script erwartet | 4.6 erwartet | **Verhältnis erwartet** | Ratchet ≥ 5× erwartet |
|---|---|---|---:|---|
| B1 `fib` (Aufrufe) | 25–50 ns je Aufruf (Ø 5,5 Befehle + `call`/`ret` über die `List`) | 120–300 ns je Aufruf | **3–8×** | auf der Kippe |
| B2 `loop` (Dispatch + `int`) | 12–25 ns je Durchlauf (5 Befehle, einer davon `rem` = 64-Bit-Division) | 100–250 ns je Durchlauf | **6–15×** | hält |
| B3 `objects` (Allokation + Felder) | Aufbau 100–200 ns je Knoten (3 Allokationen, 2 Barrieren); Lauf 15–30 ns je Knoten (5 Befehle, zwei Typtests, ein Ref-Move mit Barriere) | Aufbau 50–150 ns, Lauf 40–100 ns je Knoten | **2–4×** | verfehlt, aber nicht um mehr als 2× (≥ 2,5×) |
| Start (leeres Programm) | 1–5 ms (natives Binary, Laufzeit-Init, ein Task) | 60–150 ms (.NET-Start, JIT der VM, kein ReadyToRun) | — | — |

**Geometrisches Mittel erwartet: 4–8×**, also um die Linie. Erwartete Rangfolge der
Verhältnisse: B2 > B1 > B3 — die neue VM gewinnt am meisten beim reinen Dispatch und am wenigsten
dort, wo Referenzen bewegt werden (Interface-Werte, Barriere, Typtests). Erwartet für lyric#610:
**offen** (gestellt heute). Erwartet: keine Kontroll-Abweichung (beide Seiten rechnen in 64-Bit
ohne Überlauf; die Ergebnisse sind geschlossen nachrechenbar).

**Zusatz, geschrieben nach Lauf 1 und vor Lauf 2** (lyric#610 ist offen, also verlangt S1h
„Referenz-Moves messen"): B3 mit ROUNDS = 1 (`objects1`) trennt den Aufbau vom Lauf über die
Liste. Erwartet, schon von Lauf 1 beeinflusst (B3 gesamt dort ~34 ns je besuchtem Knoten in
Script): Script-Aufbau 10–20 ms je 10⁵ Knoten (100–200 ns je Knoten), Lauf 28–32 ns je Knoten,
also **5,5–6,5 ns je VM-Befehl im Lauf gegen ~3,2 ns in B2** — der Aufpreis der Referenzarbeit
(`get.r` mit Barriere, zwei Typtests in `same`). 4.6: Aufbau 5–15 ms, Lauf 100–120 ns je Knoten.

## Aufbau

**Programme** — je eines als `.lyrsasm` (hier) und als idiomatisches 4.x-Programm (`v46/`),
derselbe Algorithmus, dieselbe Ausgabe. Die Größen sind so gewählt, dass die 4.6-VM 0,6–1,0 s
braucht (ein Kalibrierlauf vor der Messung: fib(30) lag dort bei ~0,37 s, darum fib(32)).

| Programm | Inhalt | Orakel | VM-Befehle je Einheit: Script / 4.6 release / 4.6 debug |
|---|---|---:|---|
| `empty` | `main` gibt 0 aus | 0 | — |
| B1 `fib` | fib(32) rekursiv, 7 049 155 Aufrufe | 2178309 | innerer Aufruf 8 / 11 / 11, Blatt 3 / 3 / 3 |
| B2 `loop` | 10⁷ × `acc = (acc + i*i) % 1000003` | 990548 | Durchlauf 5 / 16 / 11 |
| B3 `objects` | Liste aus 10⁵ Knoten (`int` + Referenz), 50× summiert | 249997500000 | Aufbau 6 / 23 / 18 je Knoten, Lauf 5 / 18 / 18 je Knoten |
| `objects1` (Zusatz, nur Lauf 2) | B3 mit 1 Runde | 4999950000 | wie B3 |

Die Script-Programme sind handgeschrieben, wie ein ordentlicher Compiler sie ausgäbe: Schleifen
rotiert (Test unten, B2 mit dem fusionierten `jump.lt.i`), keine Abkürzungen über den
Algorithmus hinaus. Die 4.6-Befehle stammen von `lyrc` (`results/v46-*.disasm.txt`); das
release-Profil inlined die obersten Ebenen des `fib`-Baums in `main` (127 Aufrufstellen dort —
gegen 7 Mio. Aufrufe vernachlässigbar; `fib` selbst ist in beiden Profilen gleich) und legt in Schleifen Zwischenwerte in Slots (`stloc`/`ldloc`) — mehr Befehle
als debug, wie schon in der Dispatch-Sonde.

**Maschine.** Intel Core Ultra 5 228V (4 P- + 4 LP-E-Kerne, kein SMT), Windows 11 Pro
10.0.26200, WSL2 Arch Linux (Kernel 6.18.54.1-microsoft-standard-WSL2, 8 vCPUs), Energieschema
„Ausbalanciert". **Netzbetrieb in beiden Messläufen** (`BatteryStatus` 2 vor und nach jedem
Lauf; beim Sitzungsbeginn lief das Gerät auf Akku, 21 %, um 17:42 wurde es angeschlossen —
`results/power.txt`). Beide VMs liefen unter WSL2 aus dem Linux-Dateisystem.

**Stände.** Lyric-Script: Worktree `s1/vm-core`, Commit `85b4651b50140913bab6e78ed3efbe9039cefc53`
(`src/` unverändert), gebaut mit dem gepinnten Lyric 5 `c2e88a9620b1ae37bd1c9a35c415a243121eeefa`
(`lyric 5.0.0+c2e88a9`, `lyric5 build --profile release`, zig 0.16.0, ohne LTO), Binary 3,5 MB.
Lyric 4.6: Tag `v4.6-final` (Commit `33339164f0a9785336ece22deec4b933d2101260`), `lyrc` und
`lyrvm` mit `dotnet build -c Release` (Restore offline aus dem lokalen Paket-Cache), .NET
10.0.12. Programme mit `lyrc build --profile release` (Hauptzahl — die Spec misst gegen
„4.6 Release") und `--profile debug` (zum Vergleich) übersetzt, ausgeführt mit
`lyrvm run X.lyrbc`: der **Interpreter**, Default ohne `--jit`; .NET mit seinen Defaults
(Tiered Compilation, OSR).

## Methode

`run.lyrs`: je Messlauf eine Aufwärmrunde (nicht gezählt) und **7 Runden**, reihum (jede Runde
alle Programme in allen drei VM-Varianten, die Reihenfolge der VMs rotiert je Runde). Gemessen
wird die Wandzeit des ganzen Prozesses (`Monotonic` um `Command.output()`, also Start, Laden,
Ausführen, Ausgabe, Ende) und die CPU-Zeit des Kindes (rusage). Bericht: **Median**; „netto" =
Median minus Median des leeren Programms derselben VM. Vor jedem Lauf wartete das Skript, bis die
1-Minuten-Last in WSL zweimal hintereinander unter 1,0 lag (die parallele Sitzung fuhr bis 17:45
Testsuiten, loadavg bis 12); während der Läufe 0,67–0,88. Lauf 1 (17:46) ist der Messpunkt,
Lauf 2 (17:50) dieselbe Messung zur Prüfung der Stabilität plus `objects1`.
`derive.lyrs` rechnet die Zahlen je Einheit (`results/derived.txt`).

## Ergebnisse

Mediane in Sekunden (Wandzeit), 7 Läufe je Zelle. Lauf 1 | Lauf 2.

| Programm | Script | 4.6 release | 4.6 debug |
|---|---:|---:|---:|
| `empty` | 0,002 \| 0,002 | 0,090 \| 0,091 | 0,092 \| 0,100 |
| B1 `fib` | 0,199 \| 0,194 | 0,692 \| 0,610 | 0,659 \| 0,616 |
| B2 `loop` | 0,163 \| 0,152 | 0,973 \| 0,905 | 0,876 \| 0,786 |
| B3 `objects` | 0,171 \| 0,160 | 0,677 \| 0,671 | 0,712 \| 0,695 |
| `objects1` | — \| 0,024 | — \| 0,165 | — \| 0,167 |

**Verhältnis 4.6 / Script** (Lauf 1 | Lauf 2):

| Programm | release brutto | release netto | debug brutto | debug netto | Ratchet ≥ 5× (release) |
|---|---:|---:|---:|---:|---|
| B1 `fib` | **3,47 \| 3,15** | 3,05 \| 2,71 | 3,31 \| 3,18 | 2,88 \| 2,70 | **verfehlt**, nicht um > 2× |
| B2 `loop` | **5,98 \| 5,96** | 5,50 \| 5,45 | 5,38 \| 5,18 | 4,88 \| 4,60 | **hält** |
| B3 `objects` | **3,96 \| 4,20** | 3,48 \| 3,69 | 4,17 \| 4,35 | 3,68 \| 3,79 | **verfehlt**, nicht um > 2× |
| geom. Mittel | **4,35 \| 4,29** | 3,88 \| 3,79 | 4,20 \| 4,16 | 3,73 \| 3,61 | **verfehlt**, nicht um > 2× |

Das Verhältnis der CPU-Zeiten weicht davon um höchstens 0,07 ab (`results/run*.txt`). Die
Mediane beider Läufe liegen für Script um 2–7 %, für 4.6 um 1–13 % auseinander (am meisten
`fib` release: 0,692 gegen 0,610); innerhalb einer Zelle reicht die Spannweite (max/min) bis
1,9× (Lauf 1) bzw. 1,6× (Lauf 2) — WSL2 pinnt nicht an P-Kerne. Die Verhältnisse beider Läufe
liegen trotzdem um höchstens 0,35 auseinander (`fib`), sonst um ≤ 0,3.

**Je Einheit** (netto; Lauf 2, in Klammern Lauf 1; Befehlszahlen aus der Tabelle oben):

| | Script | 4.6 release | 4.6 debug |
|---|---:|---:|---:|
| Start (leeres Programm) | 2,5 ms (2,1) | 91 ms (90) | 100 ms (92) |
| B1 je Aufruf | 27,1 ns (28,0) | 73,6 ns (85,4) | 73,2 ns (80,5) |
| B1 je VM-Befehl | 4,9 ns (5,1) | 10,5 ns (12,2) | 10,5 ns (11,5) |
| B2 je Durchlauf | 14,9 ns (16,1) | 81,4 ns (88,3) | 68,6 ns (78,4) |
| B2 je VM-Befehl | 3,0 ns (3,2) | 5,1 ns (5,5) | 6,2 ns (7,1) |
| B3 Lauf je Knoten (aus `objects` − `objects1`) | 27,6 ns | 103,3 ns | 107,8 ns |
| B3 Lauf je VM-Befehl | 5,5 ns | 5,7 ns | 6,0 ns |
| B3 Aufbau je Knoten (Rest von `objects1`) | 191 ns | 635 ns | 562 ns |

Je VM-Befehl ist Script in B2 1,7× (gegen debug 2,1×) und im B3-Lauf kaum (1,04×) schneller als
4.6 — dort kommt der Vorsprung fast ganz daher, dass die Registermaschine 2,2–3,6× weniger Befehle
braucht. In B1 ist es umgekehrt: kaum weniger Befehle (innerer Aufruf 8 gegen 11, Blatt 3 gegen
3), dafür je Befehl samt Aufruf 2,1× schneller. Die Dispatch-Sonde (P1, 1,3 ns/Befehl, „6–9× je
Befehl") überträgt sich nicht: die echte VM kostet je skalarem Befehl ~2,3× P1, je Befehl mit
Referenzarbeit ~4×. (Befehle verschiedener Befehlssätze sind nur grob vergleichbar; 4.6s
`ldloc`/`stloc` sind billig.)

## Kontrolle

Jeder Lauf druckt sein Ergebnis; `run.lyrs` vergleicht es mit dem Orakel (geschlossen bzw. in
Python nachgerechnet) und markiert eine Abweichung als INVALID. **Alle 216 Läufe gültig** (Lauf 1:
96, Lauf 2: 120, je einschließlich Aufwärmrunde), Exit-Code überall 0 — kein Paar ist entwertet.
Schon der Rauchlauf vor der Messung lieferte in beiden VMs dieselben Ergebnisse (fib(30) =
832040).

## Urteil je Ratchet (Script ≥ 5× 4.6, Hauptzahl: release, brutto)

- **B1 `fib`: verfehlt** — 3,15–3,47× (netto 2,71–3,05×). Nicht um mehr als 2× (≥ 2,5×), aber
  netto nur knapp darüber: der schwächste Punkt der Messung sind die **Aufrufe**.
- **B2 `loop`: hält** — 5,96–5,98× (netto 5,45–5,50×). Gegen das debug-Profil netto 4,6–4,9×,
  also knapp darunter.
- **B3 `objects`: verfehlt** — 3,96–4,20× (netto 3,48–3,69×), nicht um mehr als 2×.
- **Geometrisches Mittel: verfehlt** — 4,29–4,35× (netto 3,79–3,88×), nicht um mehr als 2×. Die
  Regel „verfehlt um mehr als 2× → Plan neu schneiden" (11 Perf) greift damit **nicht**; das Ziel
  selbst ist verfehlt. (Der Ratchet gilt laut 11 Perf für die Bench-Suite — Messpunkt 3 in S7;
  Messpunkt 1 ist eine Mikro-Bench.)

## Erwartung gegen Messung

- **Script-Seite wie erwartet**: je Aufruf 27–28 ns (erwartet 25–50), je B2-Durchlauf 15–16 ns
  (12–25), B3-Lauf 27,6 ns je Knoten (15–30, oberer Rand; Zusatz 28–32: knapp darunter), Aufbau
  191 ns je Knoten (100–200, oberer Rand), Start 2,1–2,5 ms (1–5).
- **4.6 schneller als erwartet**: je Aufruf 74–85 ns (erwartet 120–300), je B2-Durchlauf
  69–88 ns (100–250) — die Erwartung stützte sich auf die P6-Zahlen der Dispatch-Sonde, unter
  Windows mit Desktop-Last und mit einer anderen, längeren Schleife gemessen. B3-Lauf 103–108 ns
  (40–100, knapp darüber; Zusatz 100–120: getroffen). B3-Aufbau 56–64 ms statt 5–15 ms: in einem
  165-ms-Prozess steckt darin vermutlich das Aufwärmen der .NET-Tiered-Compilation (nicht
  getrennt). Start 90–100 ms (60–150).
- **Verhältnisse am unteren Rand**: fib 3,2–3,5 (erwartet 3–8), loop 6,0 (6–15), objects 4,0–4,2
  (2–4, knapp darüber), Mittel 4,3 (4–8). **Rangfolge anders als erwartet**: B2 > B3 > B1 statt
  B2 > B1 > B3 — nicht die Referenzen, sondern die Aufrufe sind die teuerste Stelle relativ zu 4.6.
  Warum, ist nicht zerlegt; Kandidaten im Aufrufpfad von `interp.lyr`: `List<CallFrame>`-`push`/
  `pop` (Optional), `module.functions[a]`, zwei Wachstumsprüfungen, `spend` je Aufruf.
- lyric#610 wie erwartet offen; keine Kontroll-Abweichung, wie erwartet.

## Für die Entscheidung V3 (nur Zahlen)

- **lyric#610 (A4): `OPEN`** (`gh issue view 610 --repo lyriclang/lyric`, 2026-10-28 ~17:38 und
  ~17:53; letzte Änderung 15:56 UTC).
- Im B3-Lauf kostet ein Script-Befehl 5,5 ns, in B2 3,0 ns (und B2 enthält eine 64-Bit-Division):
  die Referenzarbeit (`get.s`/`get.r` mit Typtest `is ScriptObject`, `same` mit bis zu zwei
  Typtests, 16-Byte-Ladungen, die Speicherung von `get.r` ins Register mit Barriere) kostet grob
  **≥ 12 ns der 27,6 ns je Knoten**. Davon entfällt auf die eine Interface-Speicherung je Knoten
  nach der Werte-Sonde (+2,4 ns) etwa **2,4 ns ≈ 9 %** — Schätzung, hier nicht gemessen.
- Selbst wenn A4 diese 2,4 ns ganz wegnähme, stiege das Verhältnis des B3-Laufs von 3,7× auf
  rund 4,1× (103,3 / 25,2) — **A4 allein hebt B3 nicht über 5×**. Ein eigener Messfall nur für
  Referenz-Moves (`move.r`-Schleife) wurde nicht gebaut.
- Aufbau: 191 ns je Knoten = drei GC-Allokationen (`ScriptObject` + zwei Felder-Arrays) und zwei
  Interface-Speicherungen; schneller als 4.6s 562–635 ns, deren Zahl aber das JIT-Aufwärmen enthält.

## Grenzen

- Eine Maschine, WSL2, kein Pinnen (P-/LP-E-Kerne); Spannweite je Zelle bis 1,9×. Der
  Windows-Wirt lief nicht leer: 30–65 % CPU bei Laufbeginn (andere Sitzungen, Defender), die
  WSL-Last lag unter 0,9.
- Brutto enthält den Start: bei 4.6 ~90 ms je Prozess (.NET-Laufzeit, JIT), bei Script ~2 ms.
  „Netto" zieht den Median des leeren Programms ab und nimmt an, dass die Startkosten nicht vom
  Programm abhängen — für 4.6 nur näherungsweise (Tiered Compilation wärmt je Programm anders auf).
- Mikro-Bench aus drei Programmen: keine Strings, Arrays, Closures, Maps, Ausnahmen; wenig
  GC-Druck (3 · 10⁵ Objekte). Der Script-Bytecode ist handgeschrieben (rotierte Schleifen,
  fusionierter Vergleich+Sprung) — die Verhältnisse gelten nur, wenn der S2-Compiler mindestens
  so guten Code erzeugt.
- 4.6 lief mit .NET 10.0.12 unter Linux; die Dispatch-Sonde maß 4.6 mit 10.0.14 unter Windows.
- Ohne LTO (Release-Default von Lyric 5); `--lto` gab in der Dispatch-Sonde ~7 %.
- Die Zerlegung von B3 (Aufbau/Lauf) beruht auf einem Lauf (Lauf 2) und auf der Differenz
  zweier Mediane.

## Reproduzieren

```
# WSL. Lyric 4.6:
git clone /mnt/c/Users/Olivier/CLionProjects/lyric-script ~/dev/projects/lyric46
git -C ~/dev/projects/lyric46 checkout v4.6-final
cd ~/dev/projects/lyric46
dotnet restore src/Lyrc/Lyrc.csproj --source ~/.nuget/packages     # ebenso src/Lyrvm/Lyrvm.csproj
dotnet build src/Lyrc/Lyrc.csproj -c Release --no-restore           # ebenso src/Lyrvm/Lyrvm.csproj
# Lyric-Script: lyric.toml, src, tests, examples nach ~/dev/projects/lyric-script-bench kopieren
lyric5 build --profile release                                     # gepinnter lyric5 (script-pin)
# Messung (aus dem Worktree):
lyric-script run --allow file,process,os,clock bench/prepare.lyrs     # Kopie, lyrc, Disassembly, machine.txt
lyric-script run --allow file,process,os bench/run.lyrs --script ~/dev/projects/lyric-script-bench/out/release/x86_64-linux-gnu/lyric-script \
    --lyrvm ~/dev/projects/lyric46/src/Lyrvm/bin/Release/net10.0/lyrvm \
    --dir ~/dev/projects/lyric-script-bench/bench --runs 7 --out bench/results/run1.json
lyric-script run --allow file bench/derive.lyrs bench/results/run1.json bench/results/run2.json
```

Dateien: `*.lyrsasm` (Script), `v46/*.lyr` (4.x), `prepare.lyrs`, `run.lyrs`, `derive.lyrs` (dazu `measure.lyrs` und `sh.lyrs`, was die Skripte gemeinsam haben);
`results/`: `run1.json`/`run2.json` (alle Einzelzeiten), `run1.txt`/`run2.txt` (Tabellen),
`run1.log`/`run2.log` (Vorbereitung und Warten auf Leerlauf), `derived.txt`, `machine.txt`,
`power.txt`, `v46-*.disasm.txt` (4.6-Bytecode beider Profile). Lauf 1 lief mit `run.py` (der Python-Fassung von `run.lyrs`) ohne
`objects1`; sonst identisch.

---

# Messpunkt 3: die Bench-Suite aus Script-Quelltext

Status: **gemessen, Ratchet hält** (2026-11-09). Plan, Erwartungen und Befundweg stehen in
design/v1/spec/14 (S7k1, S7k1b, Entscheidung G). Die Erwartungen wurden dort vor jedem Lauf
geschrieben.

**Kurz:** Acht Programme laufen aus Script-Quelltext, mit warmem Cache, gegen dieselben Programme
als 4.x-Bytecode auf `lyrvm` 4.6. Das geometrische Mittel liegt bei **5,18×** (Lauf 3) und
**5,13×** (Lauf 4, Wiederholung). Der Ratchet ≥ 5× hält, am unteren Rand. Nur über die
VM-Programme B1, B2, B3 und B6 sind es 4,31× bzw. 4,34×. Lauf 1, vor den Senkungen im Codegen,
verfehlte mit 4,77×. Kontrolle: alle Läufe liefern das Orakel, 0 ungültig.

## Aufbau

| Programm | Inhalt |
|---|---|
| B1 `fib` | fib(32), wie Messpunkt 1 |
| B2 `loop` | wie Messpunkt 1 |
| B3 `objects` | wie Messpunkt 1 |
| B4 `words` | 100 000 Wörter in einem `StringBuilder`, gespalten, in einer `Map<string, int>` gezählt |
| B5 `sort` | 50 000 Zahlen, natürliche Ordnung |
| B6 `sortby` | dasselbe mit einer Lambda als Vergleich |
| B7 `map` | 100 000 Schreib- und 400 000 Lesezugriffe auf eine `Map<int, int>` |
| B8 `strings` | 700 000 Zahlen in einen `StringBuilder` |

- Quellen: `src/*.lyrs` (Script) und `v46/*.lyr` (4.x), derselbe Algorithmus, dieselbe Ausgabe.
  `oracle.lyrs` rechnet die Ausgabe unabhängig von beiden VMs nach.
- Die Programme spiegeln die 4.x-Fassungen und schreiben `while`. Sie wurden nach Lauf 1 nicht
  auf `for` umgeschrieben, sonst wäre der Ratchet schöngerechnet.
- `script` läuft die Quelle aus dem warmen Cache, so wie 4.6 Bytecode läuft, den `lyrc` vorher
  gebaut hat. `script-asm` läuft den handgeschriebenen Bytecode von Messpunkt 1 mit.
- Release-Build des Pakets. Den Cache füllt der Debug-Build desselben Commits (`--prefill`),
  solange lyric#667 einen Release-Compiler seine eigene Übersetzung verderben lässt. Der Schlüssel
  enthält Quelle, Version und Format, nicht das Profil. Prefill und Selbstübersetzung treffen sich
  auf 0,01 % der Befehle.
- Je Lauf 9 Runden plus eine Aufwärmrunde, reihum. Vor jeder Runde wird auf Leerlauf gewartet
  (Last unter 1,0). Gemessen wird die Wandzeit des ganzen Prozesses, daneben die CPU-Zeit.
- Hauptzahl: geometrisches Mittel B1–B8, brutto.

## Ergebnisse

Verhältnis brutto (4.6 / Script), Median aus 9 Runden:

| Programm | Lauf 1 f20cd9d | Lauf 2 S7k1b | Lauf 3 G | Lauf 4 G | Script, Lauf 3 | 4.6, Lauf 3 |
|---|---:|---:|---:|---:|---:|---:|
| B1 `fib` | 3,07× | 3,08× | 3,54× | 3,40× | 0,127 s | 0,451 s |
| B2 `loop` | 3,15× | 5,33× | 4,56× | 4,87× | 0,139 s | 0,631 s |
| B3 `objects` | 2,99× | 3,05× | 2,88× | 2,93× | 0,160 s | 0,460 s |
| B4 `words` | 2,93× | 2,81× | 3,16× | 3,13× | 0,178 s | 0,562 s |
| B5 `sort` | 48,4× | 50,4× | 49,6× | 43,4× | 0,012 s | 0,582 s |
| B6 `sortby` | 6,64× | 6,33× | 7,41× | 7,30× | 0,073 s | 0,541 s |
| B7 `map` | 3,64× | 3,24× | 3,50× | 3,51× | 0,239 s | 0,835 s |
| B8 `strings` | 2,70× | 2,55× | 2,76× | 2,82× | 0,276 s | 0,763 s |
| **Mittel B1–B8** | 4,77× | 4,97× | **5,18×** | **5,13×** | | |
| Mittel B1, B2, B3, B6 | 3,72× | 4,22× | 4,31× | 4,34× | | |
| von Hand `fib` / `loop` / `objects` | 4,23 / 6,33 / 4,09× | 3,72 / 6,41 / 3,66× | 4,45 / 6,31 / 3,38× | 4,20 / 6,20 / 3,45× | | |

Was sich zwischen den Läufen änderte:
- **Lauf 1 → S7k1b.** Der Compiler senkte `while` schlecht: 11 VM-Befehle je Durchlauf in
  `loop`, von Hand 5. S7k1b führte vier Senkungen ein:
  - Eine Zuweisung als Anweisung schreibt nirgendwohin.
  - Kleine Literale werden zu `add.imm`.
  - Ein Vergleich in einer Bedingung springt selbst.
  - Eine literale Bedingung springt immer oder nie.
- **S7k1b → G.** Die neue Op `jump.le.i` ließ den C-Compiler die ganze Dispatch-Schleife
  schlechter zuteilen. Derselbe handgeschriebene Text lief 7–14 % mehr Befehle. G nimmt die Op
  heraus und springt nur mit `jump.lt.i`, die VM ist wieder byte-gleich mit f20cd9d (Format 47).
  Befehle gegen f20cd9d: `loop` −34 %, `objects` −25 %, `fib` −14 %, `sort` −15 %, `sortby` −13 %,
  `map` −4,5 %, `words` −2 %, `strings` −1,6 %.

## Kontrolle

- Alle Läufe aller vier Messungen liefern das Orakel; 0 ungültig; Prefill je 9/9.
- **Befehle mit gleichem Text.** Die `.lyrsasm` von Messpunkt 1 laufen auf jedem Release-Build.
  Auf G liegen sie genau bei f20cd9d (fib 2,4552·10⁹, loop 2,8221·10⁹, objects 1,6890·10⁹). Damit
  ist eine Änderung der VM vom Bytecode des Compilers getrennt; siehe 14, Methode.
- **Lauf 4 wiederholt Lauf 3** mit demselben Binary und trifft ihn je Zelle auf 3–6 %. Nur `sort`
  liegt bei 12 ms im Rauschen des Starts.

## Grenzen

- **Wandzeit folgt nicht immer den Befehlen.** `objects` von Hand läuft auf G 17 % langsamer als
  in Lauf 1, bei gleicher VM-Quelle und gleichen Befehlen. `loop` aus dem Quelltext läuft auf G
  langsamer als auf S7k1b, bei 9 % weniger Befehlen und gleich vielen Dispatches. Das ist das
  Layout des Binarys: Der Compiler liegt in derselben C-Einheit von 32 MB. Die Sprungsimulation
  von valgrind zeigt es nicht, ihr Modell für indirekte Sprünge verfehlt in beiden Builds 99,9 %.
  Hardware-Zähler gibt es unter WSL nicht (P47, Uhr S15).
- Eine Maschine, WSL2, kein Pinnen, die Last zwischen 0,65 und 0,98. Die 4.6-Zeiten schwanken über
  die Läufe um bis zu 7 %.
- B5, B7 und B8 rufen in Script native Typen auf, die 4.6 in Bytecode schreibt. Das ist ein echter
  Vorteil der Laufzeit, aber kein Maß für die VM. Deshalb steht das VM-Mittel daneben.
- Der Release-Build braucht einen Umweg um lyric#699 (P46), und der Cache wird vom Debug-Build
  gefüllt (lyric#667).
- Der Kaltstart ist nicht Teil dieser Messung (S7k2, P21).

## Reproduzieren

```
# WSL. 4.6 wie in Messpunkt 1 (~/dev/projects/lyric46). Script: Release- und Debug-Build desselben Commits.
OUT=~/dev/projects/s7k-bench SCRIPT=<release lyric-script> \
    lyric-script run --allow file,process,os,clock bench/prepare_suite.lyrs
lyric-script run --allow file,process,os bench/suite.lyrs --script <release lyric-script> \
    --lyrvm ~/dev/projects/lyric46/src/Lyrvm/bin/Release/net10.0/lyrvm \
    --dir ~/dev/projects/s7k-bench --runs 9 --prefill <debug lyric-script> --out bench/results/suite3.json
```

Dateien: `src/*.lyrs`, `v46/*.lyr`, `oracle.lyrs`, `prepare_suite.lyrs`, `suite.lyrs` (dazu `measure.lyrs`, `sh.lyrs`). In `results/`:
`suite1`–`suite4` (`.json` mit allen Einzelzeiten, `.txt` mit den Tabellen) und
`suite-machine.txt` (Maschine und Binaries von Lauf 4).

---

## Die Skripte (SCj)

Die Skripte sind Lyric-Script (`#!/usr/bin/env lyric-script`); sie ersetzen die Python- und Shell-Fassungen.
Jedes braucht nur die Rechte, die seine Importe verlangen:

| Skript | Aufruf | Rechte |
|---|---|---|
| `oracle.lyrs` | `lyric-script run bench/oracle.lyrs` | keine |
| `derive.lyrs` | `lyric-script run --allow file bench/derive.lyrs bench/results/run1.json …` | `file` |
| `run.lyrs` | `lyric-script run --allow file,process,os bench/run.lyrs --script … --lyrvm … --dir … --runs 7 --out …` | `file`, `process`, `os` |
| `suite.lyrs` | `lyric-script run --allow file,process,os bench/suite.lyrs --script … --lyrvm … --dir … [--runs 9] --out … [--prefill …]` | `file`, `process`, `os` |
| `startup/run.lyrs` | `lyric-script run --allow file,process,os bench/startup/run.lyrs --binary profil=pfad … --script … --out …` | `file`, `process`, `os` |
| `prepare.lyrs` | `L46=… OUT=… lyric-script run --allow file,process,os,clock bench/prepare.lyrs` | `file`, `process`, `os`, `clock` |
| `prepare_suite.lyrs` | `L46=… OUT=… SCRIPT=… lyric-script run --allow file,process,os,clock bench/prepare_suite.lyrs` | `file`, `process`, `os`, `clock` |

`--help` gibt bei `oracle`, `derive`, `run` und `suite` die Hilfe aus dem Doc-Kommentar von `main`.
`measure.lyrs` (Lauf eines Prozesses mit Zeiten, Last, Median) und `sh.lyrs` (was die Shell mitbrachte:
`${X:-…}`, `cp -r`, `$(…)`, `grep`) sind Module neben den Skripten; `import` findet nur Dateien neben dem
Einstieg, deshalb teilt `startup/run.lyrs` nichts mit ihnen.

Wo das System es nicht gibt, weichen die Skripte von den Python-Fassungen ab:

- **CPU-Zeit des Kindes** (Python: `resource.getrusage`) kommt von GNU `time` (`/usr/bin/time`, sonst der Pfad
  in `LYRIC_BENCH_TIME`); ohne es ist sie 0. `std.process` kennt sie nicht.
- **Last** (`os.getloadavg`) liest `/proc/loadavg`; ohne die Datei (Windows) sind es drei Nullen.
- **Ein Prozess, der ohne Exit-Code endet** (Signal): `exit` ist -1, Python meldet die negative Signalnummer.
- `math.log` einer Zahl ≤ 0 wirft in Python; hier ist es `NaN`, das JSON schreibt `null` (Python: `NaN`).
- `run.lyrs` und `suite.lyrs` melden fehlende Pflichtoptionen mit Exit 2 und einer Zeile wie argparse, aber in
  eigenem Wortlaut; `startup/run.lyrs` liest seine Kommandozeile selbst (`--binary` kommt mehrfach vor).
- `prepare*.lyrs`: `$(…)` in `echo` ist leer, wenn das Programm fehlt (wie in der Shell); `xargs` (Anführungszeichen
  und Backslashes im Text) ist durch Leerraum-Zusammenfassen ersetzt; `prepare_suite.lyrs` kopiert `oracle.lyrs`
  statt `oracle.py`.

---

# Messpunkt 4: eingebettet

Ziele aus 11 Perf: eine VM und eine kleine Instanz eingebettet **≤ 5 ms**, eine leere Instanz
**≤ 100 KiB**. Gemessen mit `bench/embed/measure.c` über die C-ABI, WSL2, dieselbe Maschine wie
Messpunkt 3, sonst lief nichts (Last 1,5–1,7).

## Erwartung vorab

Notiert vor der ersten Messung:
- die erste Instanz aus Quelltext in einem frischen Prozess 15–30 ms, also verfehlt, wenn das
  Übersetzen zum Ziel zählt;
- aus Bytecode 0,2–1 ms;
- eine leere Instanz 30–80 KiB.

## Messung 1: verfehlt um das Achtfache

Release ließ sich nicht messen: das Laden aus Quelltext endet im Export mit einem Stack-Überlauf
(P48). Also Debug, drei Läufe:

| | Debug |
|---|---|
| erste Instanz aus Quelltext, frischer Prozess | 329–340 ms |
| weitere Instanz aus Quelltext, VM warm | 318–320 ms |
| weitere Instanz aus Bytecode | 3,3–3,5 ms |
| leere Instanz, Zuwachs des Resident Set | **801–807 KiB** |

Die lebenden Bytes nach einer vollen Sammlung zeigen die Ursache: 357 KiB je Instanz schon **vor**
`init`. Jede Instanz übersetzte oder dekodierte ihr eigenes Modul, das Prelude darin. 01 S9 und
11 Thr sagen dagegen: kompilierter Code ist unveränderlich und geteilt.

## Die Änderung

Die `Vm` hält jedes Modul, das sie übersetzt oder dekodiert, unter seinem Schlüssel: Quelltext
unter dem Schlüssel des Caches, Bytecode unter dem Hash der Quelle aus seinem Kopf und seiner
Länge. Ein Treffer bei Bytecode zählt nur bei gleichen Bytes. Die Typen werden einmal nummeriert,
bevor die erste Instanz sie liest. Das Modul wird zur Laufzeit nicht beschrieben; das ist geprüft,
die einzige Schreibstelle war die Nummerierung.

Ein Zwischenschritt mit SHA-256 über den ganzen Bytecode als Schlüssel kostete in Debug 10,5 ms
statt 3,3 ms. Der Hash war teurer als das Dekodieren selbst.

## Messung 2: gehalten

| | Debug | Release |
|---|---|---|
| erste Instanz aus Bytecode, frischer Prozess, Datei lesen eingeschlossen | 6,3–7,9 ms | **1,54–1,58 ms** |
| weitere Instanz aus Quelltext, VM warm | 1,25–1,6 ms | — |
| weitere Instanz aus Bytecode | 2,8–2,9 ms | — |
| leere Instanz, lebend nach `init` | **17,7 KiB** | — |
| leere Instanz, Zuwachs des Resident Set | 17,4 KiB | — |
| erste Instanz aus Quelltext, frischer Prozess | 267–278 ms | Stack-Überlauf |

- **≤ 5 ms hält** für das, was „eingebettet" heißt: ein Host, der seine Skripte als Bytecode
  mitbringt oder dessen VM schon läuft.
- **≤ 100 KiB hält** mit dem Faktor 5,6.
- **Nicht gehalten:** die erste Instanz aus Quelltext in einem frischen Prozess. Das ist das
  Übersetzen: Prelude, Prüfer und Codegen in Debug. In Release lässt es sich nicht messen, solange
  der Compiler in einem Export am Stack scheitert (P48, Uhr S15). Dass der Compiler die
  Strukturprüfung jeder Ausgabe macht, die 01 S10 nur für Tests und Debug vorsieht, ist ein Teil
  davon (P71).

## Grenzen

- Der Speicher ist in Debug gemessen. Release legt dieselben Objekte an, die Zahl ist eine obere
  Grenze.
- Die leere Instanz ist `pub fn f() { }`. Ihr Speicher wächst mit den Globals ihres Moduls, und das
  Prelude hat welche.
- Eine Messung, kein Pinnen.

## Reproduzieren

```
lyric5 build --lib --profile release   # und --profile debug
zig cc -O2 bench/embed/measure.c -I out/<profile>/<target> out/<profile>/<target>/liblyric_script.a     -lpthread -lm -lunwind -o measure
./measure-debug                          # schreibt small.lyrsc
./measure-release --bytecode small.lyrsc
```

---

# Messpunkt 5 (S10k)

Release-Build mit Lyric 5.1.1, die Grenzen aus 11 Perf. Intel Core Ultra 5 228V, Windows 11, ohne WSL. Die
Maschine war geteilt und bei **93–100 % Last**; zum Vergleich braucht ein leeres C-Programm hier 74 ms
(Median aus 60, Minimum 43 ms).

**Der Build** geht ohne den Umweg von P46: 151 s, `out/` höchstens 119 MiB, das Programm 6,4 MiB. Die
Konformanz besteht (1458 Fälle; ein Fall lief unter Last in die 60 s des Läufers und besteht allein).

| Messung | Grenze | Gemessen (Median) | Urteil |
|---|---|---|---|
| `hello.lyrs` warm, ganzer Prozess | ≤ 10 ms | 41 und 45 ms (Minimum 31 und 35; n = 80) | hier nicht messbar |
| `hello.lyrs` kalt | ≤ 50 ms | 134 und 140 ms (Minimum 114 und 120; n = 80) | hier nicht messbar, siehe unten |
| erste Instanz aus Bytecode, frischer Prozess | ≤ 5 ms | 7,0 ms (5,3 bis 14,6; n = 20) | hier nicht entscheidbar |
| leere Instanz, lebend nach `init` | ≤ 100 KiB | 10,9 KiB (private Bytes 10–18 KiB) | hält |
| ein Aufruf des Hosts | ≤ 5 µs | 12,4 bis 13,1 µs (7 Läufe, kleinster Block 10,1 µs) | hier nicht entscheidbar, siehe unten |
| `std.codec`, ungenutzt, beim Kaltstart | ≤ 2 % | Verhältnis 0,99 und 1,01 (Quartile 0,89 bis 1,11) | hier nicht messbar |
| `std.toml` liest 1 MB | — | 2,7 s (2,3 bis 3,1; 9 Mal) | — |

- **Kalt** liegt um 90–95 ms über warm: das Übersetzen. Messpunkt 3 maß kalt 30 ms, auf Linux und ohne diese Last;
  ob die 50 ms noch halten, entscheidet eine ruhige Maschine.
- **Aus Quelltext** lädt die eingebettete VM jetzt auch in Release (P48): die erste Instanz 82–163 ms, eine
  weitere bei warmer VM 6–8 ms (Messpunkt 4, Debug: 1,25 ms). Aus Bytecode warm 0,5–0,8 ms.
- **Der Aufruf** zählt hier vier Funktionen der C-ABI: Argument, Aufruf, zweimal `lyrs_release`. Schon ein
  `lyrs_release(0)` kostet hier mindestens 1,2 µs, Argument und Freigabe mindestens 2,3 µs, der Aufruf mit seinem
  `lyrs_release` mindestens 7,6 µs, und dieselbe Runde schwankt von Lauf zu Lauf zwischen 11 und 103 µs. Ein Host in Lyric 5 ruft
  ohne diese Grenze auf (S10j: unter 2 µs). Ob die 5 µs in C halten, entscheidet eine ruhige Maschine.
- **`std.codec`**: verglichen mit dem Commit vor S10e (`bbe2f3b`, mit 5.1.1 gebaut), 80 Paare abwechselnd,
  zweimal. Der Vergleich enthält alles, was seither dazukam.
- **Strukturprüfung** (P71): `check(module)` kostet 0,42 ms bei `hello` (0,3 % des kalten Laufs) und 1,8 ms
  bei `topwords` (0,5 %), Median aus 15, mit einer Messung, die nicht im Quelltext liegt.

## Reproduzieren

```
lyric build --profile release
lyric build --lib --profile release
zig cc -O2 bench/embed/measure.c -I out/release/<target> out/release/<target>/liblyric_script.a \
    -lshell32 -lws2_32 -lpsapi -o measure          # Linux: -lpthread -lm -lunwind
./measure                                          # schreibt small.lyrsc
./measure --bytecode small.lyrsc
```

# Messpunkt 6 (S15)

Die Grenzen von Messpunkt 5 noch einmal, auf ruhiger Maschine: Release-Build mit Lyric 5.1.1 (`d3b47af`), Intel
Core Ultra 5 228V, Windows 11, Netzbetrieb, kein Build und kein Test daneben. Gewertet sind zwei Durchgänge zu je
100 Runden, in jeder Runde alle Fälle in wechselnder Reihenfolge; alle Ausgaben stimmten. Zwei Durchgänge davor
liefen noch in Nachläufer der letzten Builds: dort streut schon das leere Programm um das Vierfache. Sie stehen mit in
`results/bounds.txt` (warm 22 ms, kalt 60 und 61 ms, der Aufruf aus C 5,0 bis 6,0 µs).

| Messung | Grenze | Gemessen (Median) | Urteil |
|---|---|---|---|
| `hello.lyrs` warm, ganzer Prozess | ≤ 10 ms | 17,8 und 18,3 ms (Minimum 14,3) | **verfehlt** |
| `hello.lyrs` kalt, ganzer Prozess | ≤ 50 ms | 55,1 und 54,0 ms (Minimum 43,4) | **verfehlt**, um ein Zehntel |
| erste Instanz aus Bytecode, frischer Prozess | ≤ 5 ms | 2,7 und 3,0 ms (n = 30) | hält |
| leere Instanz, lebend nach `init` | ≤ 100 KiB | 10,9 KiB (private Bytes 14 KiB) | hält |
| ein Aufruf des Hosts aus C, mit Argument und Freigaben | ≤ 5 µs | 4,5 bis 5,3 µs, 8 von 10 Läufen unter 5 | hält, knapp, nur auf ruhiger Maschine |

- **Woraus der Start besteht:** ein leeres C-Programm braucht hier 7,3 und 7,4 ms, `lyric-script --version` 11,8 ms, `hello`
  warm 18 ms. Über dem leeren Programm liegen warm also 10,5 bis 11 ms und kalt 47 bis 48 ms. Messpunkt 2 (warm
  1,4 ms) und Messpunkt 3 (kalt 30 ms) liefen auf Linux, wo ein Prozess weit weniger kostet; auf Linux ist Messpunkt
  6 **nicht** gemessen.
- **Die erste Instanz aus Quelltext** kostet 31 bis 43 ms, das ist das Übersetzen des Preludes; ein Host, dem das zu viel
  ist, behält den Bytecode.
- **Bench-Suite**, nur Script (kein 4.6 auf dieser Maschine): `fib` 189, `loop` 199, `objects` 139, `words` 257, `sort` 27, `sortby` 111,
  `map` 292, `strings` 388 ms. Gegen Messpunkt 3 (Linux, Lyric 5.0) sind das ohne den Start bei `objects` und `sort` weniger
  oder gleich viel, sonst 22 bis 43 % mehr. An der VM seit SC liegt es nicht: `sc-complete`, `s8-complete`, `s9-complete`,
  S10k und dieser Stand, alle mit 5.1.1 gebaut und abwechselnd gemessen, zeigen keine Richtung (unter Last, nur ein
  Hinweis). Ob es Windows ist oder der C-Code von Lyric 5.1.1, ist offen; das Verhältnis zu 4.6 ist hier nicht belegt.
