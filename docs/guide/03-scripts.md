# Scripts

One script, a report about a log, grows through this chapter. This is the log it reads, `log.txt`:

```text file=log.txt
2026-03-01 INFO started
2026-03-01 ERROR disk full
2026-03-02 WARN slow answer
2026-03-04 ERROR disk full
garbage
2026-03-05 ERROR no route
```

## The command line is `main`'s signature

Where a script has `fn main`, its parameters are the script's arguments: a parameter without a default is an
argument, one with a default an option `--name value`, a `bool` a flag `--name`, a `?T` an option that may be
left out. The `///` lines above `main` are the help, and `(-l)` gives an option a short form.

```lyrs file=count.lyrs
import std.fs { lines }

/// Counts the lines of a log that hold a level.
/// file: the log, a line per event
/// level (-l): the level to count
fn main(file: string, level: string = "ERROR") {
    var count = 0
    for (line in lines(file)) {
        if (line.contains(level)) {
            count += 1
        }
    }
    println(f"{count} lines with {level}")
}
```

```console
$ lyric-script run --allow file count.lyrs log.txt
3 lines with ERROR
$ lyric-script run --allow file count.lyrs log.txt -l WARN
1 lines with WARN
$ lyric-script run count.lyrs --help
Counts the lines of a log that hold a level.

usage: count [options] <file>

arguments:
  <file>               the log, a line per event

options:
  -l, --level <level>  the level to count (default: ERROR)
  -h, --help           show this help
```

`lines` reads a file, so the script needs the right `file` ([chapter 4](04-rights.md)).

## Patterns and errors

`re"…"` is a regular expression, checked when the script compiles; `captures` gives the groups of the first
match, or `null`. A function that fails throws an error: a type that conforms to `Error`. What a function
throws is inferred, and `throws` states it where you want it checked. `try` and `catch` take errors by their
type; an error that leaves the script ends it with exit code 1.

```lyrs file=report.lyrs
import std.fs { lines }

struct BadLine :: Error {
    line: string
    fn message(): string = f"not an event: {this.line}"
}

struct Event {
    level: string
    message: string
}

fn parse(line: string): Event throws BadLine {
    let c = re"^\d{4}-\d\d-\d\d (\w+) (.*)$".captures(line) ?? throw BadLine { line }
    return Event { level = c[1]!, message = c[2]! }
}

/// Counts the messages of a level.
/// file: the log, a line per event
/// level (-l): the level to report
fn main(file: string, level: string = "ERROR") {
    var messages: Map<string, int> = [:]
    for (line in lines(file)) {
        try {
            let e = parse(line)
            if (e.level == level) {
                messages[e.message] = (messages[e.message] ?? 0) + 1
            }
        } catch (e: BadLine) {
            eprintln(f"skipped, {e.message()}")
        }
    }
    for ((message, n) in messages) {
        println(f"{n:>3} {message}")
    }
}
```

```console
$ lyric-script run --allow file report.lyrs log.txt
skipped, not an event: garbage
  2 disk full
  1 no route
$ lyric-script run --allow file report.lyrs log.txt --level INFO
skipped, not an event: garbage
  1 started
```

A file that is not there is an `IoError` of kind `NotFound`, and since nothing catches it here, it ends the run:

```console exit=1
$ lyric-script run --allow file report.lyrs none.txt
error: not found: none.txt (opened to read)
    at File.openWith (std/fs.lyrs:94)
    at File.open (std/fs.lyrs:53)
    at lines (std/fs.lyrs:224)
    at main (line 23)
    at <script> (line 21)
```

Where a failure is an answer, `try?` gives `null` instead of the error. `try!` ends the script with a panic.

## Dates, JSON and exit codes

`std.time` has dates and times, and a date is parsed like a number. `std.json` writes a value of your own types
once the type lists `Codable`. `exit(n)` ends the script with that code; `fn main(): int` gives it as a result
too.

```lyrs file=report2.lyrs
import std.fs { lines, writeText }
import std.json
import std.time { Date }

struct Event {
    date: Date
    level: string
    message: string
}

struct Report :: Codable {
    level: string
    since: Date
    messages: Map<string, int>
}

fn parse(line: string): ?Event {
    let c = re"^(\S+) (\w+) (.*)$".captures(line)
    if (c == null) {
        return null
    }
    let date = try? Date.parse(c[1]!)
    return if (date == null) null else Event { date, level = c[2]!, message = c[3]! }
}

/// Reports the messages of a level as JSON.
/// file: the log, a line per event
/// level (-l): the level to report
/// out (-o): write the report to this file
fn main(file: string, level: string = "ERROR", out: ?string) {
    var messages: Map<string, int> = [:]
    var dates: Date[] = []
    for (line in lines(file)) {
        let e = parse(line)
        if (e == null) {
            continue
        }
        if (e.level == level) {
            messages[e.message] = (messages[e.message] ?? 0) + 1
            dates.push(e.date)
        }
    }
    if (dates.isEmpty()) {
        eprintln(f"no {level} in {file}")
        exit(3)
    }
    let report = Report { level, since = dates.min()!, messages }
    let text = json.encode(report, 2)
    if (let path = out) {
        writeText(path, text)
    } else {
        println(text)
    }
}
```

```console
$ lyric-script run --allow file report2.lyrs log.txt
{
  "level": "ERROR",
  "since": "2026-03-01",
  "messages": {
    "disk full": 2,
    "no route": 1
  }
}
$ lyric-script run --allow file report2.lyrs log.txt -o report.json
```

```console exit=3
$ lyric-script run --allow file report2.lyrs log.txt -l DEBUG
no DEBUG in log.txt
```

## Running programs

`` $`…` `` starts a program and gives its output. No shell takes part: the words are split at blanks, and each
`{x}` is one argument, a `string[]` several. A program that ends with another code than 0 throws a
`ProcessError`. It needs the right `process`. The finished script asks `git` for a fingerprint of the log, so
that a report says which log it is about:

```lyrs file=report3.lyrs
import std.fs { lines, writeText }
import std.json
import std.process { ProcessError }
import std.time { Date }

struct Report :: Codable {
    log: string
    level: string
    since: Date
    messages: Map<string, int>
}

fn fingerprint(file: string): string =
    try $`git hash-object {file}` catch (e: ProcessError) "unknown"

/// Reports the messages of a level as JSON.
/// file: the log, a line per event
/// level (-l): the level to report
/// out (-o): write the report to this file
fn main(file: string, level: string = "ERROR", out: ?string) {
    var messages: Map<string, int> = [:]
    var dates: Date[] = []
    for (line in lines(file)) {
        let c = re"^(\S+) (\w+) (.*)$".captures(line)
        if (c == null || c[2]! != level) {
            continue
        }
        messages[c[3]!] = (messages[c[3]!] ?? 0) + 1
        dates.push(Date.parse(c[1]!))
    }
    if (dates.isEmpty()) {
        eprintln(f"no {level} in {file}")
        exit(3)
    }
    let report = Report { log = fingerprint(file), level, since = dates.min()!, messages }
    let text = json.encode(report, 2)
    if (let path = out) {
        writeText(path, text)
    } else {
        println(text)
    }
}
```

```console
$ lyric-script run --allow file,process report3.lyrs log.txt
{
  "log": "2575d60f4c9fd13634b119362f08d2e26b1cec7f",
  "level": "ERROR",
  "since": "2026-03-01",
  "messages": {
    "disk full": 2,
    "no route": 1
  }
}
```

## What else is there

The standard library has `std.fs` and `std.path` for files and paths, `std.os` for the environment,
`std.process` for programs where a command literal is not enough, `std.cli` for commands with their own
options, `std.csv`, `std.toml`, `std.net.http`, `std.term` for the terminal, `std.log` and more. The
[specification's chapter on it](https://github.com/lyriclang/lyric-spec/blob/script/spec/12-stdlib.md) says
what each holds.

Next: [rights](04-rights.md). Back: [the language](02-language.md).
