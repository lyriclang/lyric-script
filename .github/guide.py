#!/usr/bin/env python3
"""Checks the README and docs/guide: every piece of code runs, and the links resolve.

    python .github/guide.py <lyric-script binary> [chapter.md ...]
    python .github/guide.py --links <file or folder> ...

The pieces are fenced blocks; the first word of the info string says what a block is.

    lyrs                a whole script. It is run, and its standard output is the `output` block
                        that follows, or nothing. Options: allow=R, args="a b", exit=N.
    lyrs file=NAME      a file of the chapter. It is checked; a `console` block after it names it,
                        unless it is marked `module`: it names the file, or runs in its folder.
    lyrs part           a fragment. It is checked, after the text of a `<!-- context ... -->`
                        comment right above it, if there is one.
    output              what the `lyrs` block before it prints.
    console             lines `$ lyric-script ...` (or `lys`), each followed by all it writes, on
                        both streams. Options: exit=N, stdin=FILE, cwd=DIR.
    text file=NAME      a file of the chapter, also `toml file=NAME`, which must parse.
    json                must parse.
    json launch         the arguments of a `launch` request: a session with `lyric-script dap` is
                        run with them to its end, which must succeed with exit code 0.
    lyric from=P#NAME   host code: the lines of the file P between `[guide: NAME]` and
    c from=P#NAME       `[/guide: NAME]`, the common indentation taken off.

The files of a chapter share one folder, made new and removed afterwards, with its own bytecode
cache and trust list. Where a run writes that folder's path, the chapter writes `<dir>`.
The line numbers behind `std/….lyrs:` in a backtrace are not compared.
"""
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import textwrap
import threading
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GUIDE = ROOT / "docs" / "guide"

FENCE = re.compile(r"^(`{3,})[ \t]*(.*)$")


class Block:
    def __init__(self, info, line, body, context):
        words = shlex.split(info)
        self.lang = words[0] if words else ""
        self.options = {}
        self.flags = set()
        for word in words[1:]:
            if "=" in word:
                key, value = word.split("=", 1)
                self.options[key] = value
            else:
                self.flags.add(word)
        self.line = line
        self.body = body
        self.context = context


def blocks_of(text):
    lines = text.split("\n")
    found = []
    context = []
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.strip() == "<!-- context":
            context = []
            i += 1
            while lines[i].strip() != "-->":
                context.append(lines[i])
                i += 1
            i += 1
            continue
        match = FENCE.match(line)
        if not match:
            if line.strip():
                context = []
            i += 1
            continue
        fence, info = match.group(1), match.group(2)
        start = i + 1
        i += 1
        while i < len(lines) and lines[i] != fence:
            i += 1
        if i == len(lines):
            raise SystemExit(f"a fence opened at line {start} is not closed")
        body = "".join(l + "\n" for l in lines[start:i])
        found.append(Block(info, start, body, "".join(l + "\n" for l in context)))
        context = []
        i += 1
    return found


def region(path, name):
    """The lines of a source file between its two markers."""
    lines = (ROOT / path).read_text(encoding="utf-8").split("\n")
    begin = [i for i, l in enumerate(lines) if f"[guide: {name}]" in l]
    end = [i for i, l in enumerate(lines) if f"[/guide: {name}]" in l]
    if len(begin) != 1 or len(end) != 1 or end[0] <= begin[0]:
        raise ValueError(f"{path} has no one region '{name}'")
    inside = [l for l in lines[begin[0] + 1 : end[0]] if "[guide: " not in l and "[/guide: " not in l]
    return textwrap.dedent("".join(l + "\n" for l in inside))


class Chapter:
    def __init__(self, binary, path, folder):
        self.binary = binary
        self.path = path
        self.folder = Path(folder)
        self.env = dict(os.environ)
        self.env["LYRIC_SCRIPT_CACHE"] = str(self.folder / ".cache")
        self.env["LYRIC_SCRIPT_CONFIG"] = str(self.folder / ".config")
        for name in ("NO_COLOR", "FORCE_COLOR"):
            self.env.pop(name, None)
        self.failures = []
        self.ran = 0

    def fail(self, block, said):
        self.failures.append(f"{self.path.name}:{block.line}: {said}")

    def write(self, name, body):
        target = self.folder / name
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(body.encode("utf-8"))

    def start(self, arguments, cwd=None, stdin=b"", merge=False):
        done = subprocess.run(
            [self.binary, *arguments],
            cwd=cwd or self.folder,
            env=self.env,
            input=stdin,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT if merge else subprocess.PIPE,
            timeout=120,
        )
        said = self.text(done.stdout)
        errors = "" if merge else self.text(done.stderr)
        return done.returncode, said, errors

    def text(self, bytes_of_output):
        """What a run wrote, with the chapter's folder written `<dir>`: it differs on every machine."""
        said = bytes_of_output.decode("utf-8", "replace").replace("\r\n", "\n")
        return said.replace(self.folder.resolve().as_posix(), "<dir>")

    def same(self, block, what, wanted, got):
        # a line of a standard module moves with every edit of it: any number will do there
        def loose(said):
            return re.sub(r"(std/[\w/]+\.lyrs:)\d+", r"\1N", said).rstrip("\n")

        if loose(wanted) != loose(got):
            self.fail(block, f"{what} differs\n--- the guide\n{wanted}--- the run\n{got}---")

    def script(self, block, following):
        name = block.options.get("file")
        if "part" in block.flags:
            self.write("part.lyrs", block.context + block.body)
            code, said, errors = self.start(["check", "part.lyrs"])
            self.ran += 1
            if code != 0 or said or errors:
                self.fail(block, f"the part does not compile cleanly (exit {code})\n{said}{errors}")
            return
        if name:
            self.write(name, block.body)
            code, said, errors = self.start(["check", name])
            self.ran += 1
            if code != 0 or said or errors:
                self.fail(block, f"{name} does not compile cleanly (exit {code})\n{said}{errors}")
            return
        self.write("snippet.lyrs", block.body)
        arguments = ["run"]
        if "allow" in block.options:
            arguments += ["--allow", block.options["allow"]]
        arguments += ["snippet.lyrs", *shlex.split(block.options.get("args", ""))]
        code, said, errors = self.start(arguments)
        self.ran += 1
        wanted = int(block.options.get("exit", "0"))
        if code != wanted or errors:
            self.fail(block, f"exit {code}, expected {wanted}\n{errors}")
        output = following.body if following is not None and following.lang == "output" else ""
        self.same(block, "the output", output, said)

    def console(self, block):
        commands = []
        for line in block.body.rstrip("\n").split("\n"):
            if line.startswith("$ "):
                commands.append((line[2:], []))
            elif commands:
                commands[-1][1].append(line)
            else:
                self.fail(block, "a console block starts with a command")
                return
        cwd = self.folder / block.options.get("cwd", ".")
        for index, (command, output) in enumerate(commands):
            words = shlex.split(command)
            stdin = b""
            if "stdin" in block.options:
                stdin = (cwd / block.options["stdin"]).read_bytes()
            if len(words) > 2 and words[-2] == "<":
                stdin = (cwd / words[-1]).read_bytes()
                words = words[:-2]
            if words[0] not in ("lyric-script", "lys"):
                self.fail(block, f"only lyric-script and lys are run, not '{words[0]}'")
                return
            code, said, _ = self.start(words[1:], cwd=cwd, stdin=stdin, merge=True)
            self.ran += 1
            last = index == len(commands) - 1
            wanted = int(block.options.get("exit", "0")) if last else 0
            if code != wanted:
                self.fail(block, f"'{command}' exits with {code}, expected {wanted}\n{said}")
            self.same(block, f"what '{command}' writes", "".join(l + "\n" for l in output), said)

    def launch(self, block):
        """One debug session: initialize, launch, configurationDone, and on to the end."""
        arguments = json.loads(block.body)
        adapter = subprocess.Popen(
            [self.binary, "dap"], cwd=self.folder, env=self.env, stdin=subprocess.PIPE, stdout=subprocess.PIPE
        )
        watchdog = threading.Timer(60, adapter.kill)
        watchdog.start()
        sent = []

        def send(command, **more):
            sent.append(command)
            body = json.dumps({"seq": len(sent), "type": "request", "command": command, **more}).encode()
            adapter.stdin.write(b"Content-Length: %d\r\n\r\n" % len(body) + body)
            adapter.stdin.flush()

        def receive():
            length = None
            while True:
                line = adapter.stdout.readline()
                if not line:
                    raise ValueError("the adapter ended without saying 'terminated'")
                if line == b"\r\n":
                    return json.loads(adapter.stdout.read(length))
                name, value = line.split(b":", 1)
                if name.lower() == b"content-length":
                    length = int(value)

        try:
            send("initialize", arguments={"adapterID": "guide"})
            send("launch", arguments=arguments)
            code = None
            while True:
                message = receive()
                if message["type"] == "response" and not message["success"]:
                    raise ValueError(f"'{message['command']}' was refused: {message.get('message')}")
                event = message.get("event")
                if event == "initialized":
                    send("configurationDone")
                elif event == "stopped":
                    send("continue", arguments={"threadId": 1})
                elif event == "exited":
                    code = message["body"]["exitCode"]
                elif event == "terminated":
                    break
            send("disconnect")
            self.ran += 1
            if code != 0:
                self.fail(block, f"the debugged script exits with {code}")
        finally:
            adapter.stdin.close()
            adapter.wait()
            watchdog.cancel()

    def check(self):
        blocks = blocks_of(self.path.read_text(encoding="utf-8"))
        for index, block in enumerate(blocks):
            following = blocks[index + 1] if index + 1 < len(blocks) else None
            try:
                if block.lang == "lyrs":
                    self.script(block, following)
                    name = block.options.get("file")
                    if name and "module" not in block.flags:
                        later = blocks[index + 1 :]
                        if not any(runs(b, name) for b in later):
                            self.fail(block, f"no console block after it runs {name}")
                elif block.lang == "output":
                    before = blocks[index - 1] if index else None
                    if not (before and before.lang == "lyrs" and not before.flags and "file" not in before.options):
                        self.fail(block, "an output block follows a script that is run")
                elif block.lang == "console":
                    self.console(block)
                elif block.lang in ("text", "toml") and "file" in block.options:
                    if block.lang == "toml":
                        tomllib.loads(block.body)
                    self.write(block.options["file"], block.body)
                elif block.lang == "toml":
                    tomllib.loads(block.body)
                elif block.lang == "json" and "launch" in block.flags:
                    self.launch(block)
                elif block.lang == "json":
                    json.loads(block.body)
                elif block.lang in ("lyric", "c") and "from" in block.options:
                    path, name = block.options["from"].split("#")
                    self.ran += 1
                    self.same(block, f"the piece from {path}", block.body, region(path, name))
                else:
                    self.fail(block, f"a block '{block.lang}' that nothing checks")
            except (OSError, ValueError, subprocess.TimeoutExpired) as error:
                self.fail(block, str(error))


def runs(block, name):
    """Whether a console block runs the file: it names it, or runs in the folder it is in."""
    if block.lang != "console":
        return False
    folder = block.options.get("cwd")
    return Path(name).name in block.body or bool(folder and name.startswith(folder + "/"))


def slug(heading):
    """The anchor GitHub gives a heading."""
    text = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", heading).strip().lower()
    text = re.sub(r"[^\w\- ]", "", text)
    return text.replace(" ", "-")


def prose(text):
    """The lines outside fenced blocks."""
    fence = None
    for line in text.split("\n"):
        match = FENCE.match(line)
        if fence is None and match:
            fence = match.group(1)
        elif fence is not None and line == fence:
            fence = None
        elif fence is None:
            yield line


def anchors(path):
    seen = {}
    found = set()
    for line in prose(path.read_text(encoding="utf-8")):
        match = re.match(r"^#{1,6}\s+(.*)$", line)
        if match:
            name = slug(match.group(1))
            count = seen.get(name, 0)
            seen[name] = count + 1
            found.add(f"{name}-{count}" if count else name)
    return found


def check_links(paths):
    files = []
    for path in paths:
        path = Path(path)
        files += sorted(path.rglob("*.md")) if path.is_dir() else [path]
    failures = []
    checked = 0
    for path in files:
        text = "\n".join(prose(path.read_text(encoding="utf-8")))
        text = re.sub(r"`[^`\n]*`", "``", text)
        for target in re.findall(r"\]\(([^()\s]+)\)", text):
            if re.match(r"^[a-z]+:", target):
                continue
            checked += 1
            name, _, anchor = target.partition("#")
            linked = (path.parent / name).resolve() if name else path.resolve()
            if not linked.exists():
                failures.append(f"{path}: no file for the link '{target}'")
            elif anchor and anchor not in anchors(linked):
                failures.append(f"{path}: no heading for the link '{target}'")
    return checked, failures


def main(argv):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    if len(argv) >= 2 and argv[0] == "--links":
        checked, failures = check_links(argv[1:])
        print("\n".join(failures + [f"links: {checked} checked, {len(failures)} broken"]))
        return 1 if failures else 0
    if not argv:
        print(__doc__)
        return 2
    binary = str(Path(argv[0]).resolve())
    chapters = [Path(a).resolve() for a in argv[1:]] or [ROOT / "README.md", *sorted(GUIDE.glob("*.md"))]
    failures = []
    ran = 0
    for path in chapters:
        folder = tempfile.mkdtemp(prefix="lys-guide-")
        try:
            chapter = Chapter(binary, path, folder)
            chapter.check()
        finally:
            shutil.rmtree(folder, ignore_errors=True)
        failures += chapter.failures
        ran += chapter.ran
        print(f"{path.relative_to(ROOT) if path.is_relative_to(ROOT) else path.name}: {chapter.ran} pieces, {len(chapter.failures)} failed")
    links, broken = check_links(chapters)
    failures += broken
    for failure in failures:
        print(failure)
    print(f"guide: {ran} pieces run, {links} links, {len(failures)} failures")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
