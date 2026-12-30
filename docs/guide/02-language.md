# The language

For someone who can program. Each section is one idea and one script.

## Values and types

`int` is a 64-bit integer, `float` a 64-bit floating point number, and there are no other widths. `bool`,
`char` and `string` complete the basic types. An `int` is widened where a `float` is wanted; nothing is
narrowed on its own, so `as` says so. A value of any type can be printed.

```lyrs
let count: int = 7
let ratio: float = count
println(ratio / 2)
println(count / 2)
println(9.99 as int)
println('A' as int)
```

```output
3.5
3
9
65
```

## `let` and `var`

`let` binds a name once, `var` a name that can be assigned again. The type is inferred where it is not
written. A statement ends at the end of its line; a line that ends in an operator, a comma or an open bracket
goes on in the next.

```lyrs
let name = "Ada"
var visits = 0
visits += 1
let total = visits +
    10
println(f"{name}: {total}")
```

```output
Ada: 11
```

## Functions and lambdas

A function's body is a block, or `=` and one expression, whose type is then the result. A parameter can have
a default, and a call can name an argument, `mark: "?"`. A lambda is written `x => x * 2`; where a function is the last
argument, it can follow the call as a block, with `it` for its one parameter.

```lyrs
fn greet(name: string, mark: string = "!") = f"Hello, {name}{mark}"

fn apply(n: int, f: fn(int) -> int): int {
    return f(n)
}

println(greet("Ada"))
println(greet("Ada", mark: "?"))
println(apply(20, n => n + 1))
println([1, 2, 3].map { it * it })
```

```output
Hello, Ada!
Hello, Ada?
21
[1, 4, 9]
```

## Strings and f-strings

A string is UTF-8: `length()` counts bytes and `charCount()` characters. In an f-string `{x}` puts a value in,
and `{x:>6}` or `{x:.2f}` format it. `"""` holds a text of several lines and drops the indentation of its
closing quotes.

```lyrs
let word = "naïve"
println(f"{word.length()} bytes, {word.charCount()} characters")
println(f"[{word.toUpper():>8}] {3.14159:.2f}")
println("a,b,c".split(",").toList())
println("""
    two
    lines
    """)
```

```output
6 bytes, 5 characters
[   NAÏVE] 3.14
["a", "b", "c"]
two
lines
```

## Lists

`T[]` is a list that grows. It is a reference: a `let` fixes which list the name means, not what the list
holds. `map`, `filter`, `sorted` and the rest answer a new list, and ranges have them too.

```lyrs
let xs = [5, 2, 9]
xs.push(1)
println(xs.sorted())
println(xs.filter { it > 1 })
println(f"{xs.length()} items, first {xs[0]}, last {xs[^1]}")
println((0..4).map { it * 10 })
println(xs[1..3])
```

```output
[1, 2, 5, 9]
[5, 2, 9]
4 items, first 5, last 1
[0, 10, 20, 30]
[2, 9]
```

## Maps and sets

`Map<K, V>` keeps its keys in the order they came. `m[k]` is the value or `null`, and `m[k] = null` takes the
key out — in a map of optional values too, where `m.insert(k, null)` keeps it with `null`. A struct is a key by its
fields; one that writes its own `equals` writes `hash` too. `Set<T>` and `Deque<T>` are there the same way, without an import.

```lyrs
var counts: Map<string, int> = [:]
for (word in "to be or not to be".words()) {
    counts[word] = (counts[word] ?? 0) + 1
}
println(counts)
println("be" in counts)
let seen: Set<int> = [1, 2, 2, 3]
println(seen)
```

```output
{"to": 2, "be": 2, "or": 1, "not": 1}
true
{1, 2, 3}
```

## `if` and `match`

Both are expressions. A `match` covers every value of what it looks at, or the script does not compile. A
pattern can take apart a variant, a tuple or a list, and a guard `if` narrows an arm.

```lyrs
fn describe(xs: int[]): string = match (xs) {
    [] => "none",
    [one] => f"one: {one}",
    [first, .., last] if first == last => "same ends",
    [first, ..rest] => f"{first} and {rest.length()} more",
}

println(describe([]))
println(describe([7]))
println(describe([1, 2, 1]))
println(describe([1, 2, 3]))
println(if (2 > 1) "yes" else "no")
```

```output
none
one: 7
same ends
1 and 2 more
yes
```

## Optionals

`?T` is a `T` or `null`. `??` gives another value for `null`, `?.` goes on only where there is one, `!` insists
and panics on `null`. After a test against `null` the name has the type `T`.

```lyrs
let ages = ["Ada": 36]
let age: ?int = ages["Bo"]
println(age ?? -1)
println(ages["Ada"]! + 1)
if (let a = ages["Ada"]) {
    println(f"Ada is {a}")
}
```

```output
-1
37
Ada is 36
```

## Structs

A `struct` is a value that never changes: `with` makes a copy with other values. It compares field by field.

```lyrs
struct Point {
    x: int
    y: int
    fn dist2(): int = this.x * this.x + this.y * this.y
}

let a = Point { x = 1, y = 2 }
let b = a with { x = 5 }
println(a)
println(b.dist2())
println(a == Point { x = 1, y = 2 })
```

```output
Point { x = 1, y = 2 }
29
true
```

A field of a struct is written where the struct itself can be assigned — a `var`, a `var` field of an object, an
element of a list —: `p.x = 3` is short for `p = p with { x = 3 }`, and `+=`, `??=`, `++` and longer paths work
the same way. What holds the old value keeps it.

```lyrs
struct Point {
    x: int
    y: int
}
struct Player {
    pos: Point
}

var p = Player { pos = Point { x = 1, y = 2 } }
let before = p
p.pos.x += 10
println(p.pos)
println(before.pos)

let all = [p]
all[0].pos.y++
println(all[0].pos)
```

```output
Point { x = 11, y = 2 }
Point { x = 1, y = 2 }
Point { x = 11, y = 3 }
```

A `let`, a parameter and the binding of a `for` cannot be assigned, so their fields are not written.

## Classes

A `class` is a reference to an object that can change: its `var` fields are written by any code that holds it.

```lyrs
class Account {
    var balance: int = 0
    fn pay(amount: int) {
        this.balance += amount
    }
}

let mine = Account { }
let same = mine
mine.pay(10)
println(same.balance)
println(same)
```

```output
10
Account { balance = 10 }
```

Every value prints, an object with its fields. One that reaches itself is written once: further in it is
`Node { … }`, and a list or a map that holds itself is `[…]` or `{…}`.

```lyrs
class Node {
    var next: ?Node = null
}

let node = Node { }
node.next = node
println(node)
```

```output
Node { next = Node { … } }
```

An iterator of the standard library prints as `SplitIter { … }`, with nothing of where it is: `toList()` gives
what it walks.

## Enums

An `enum` lists the variants a value can be; a variant may hold values. Where the type is expected, `.Red`
names a variant of it.

```lyrs
enum Shape {
    Circle(float),
    Rect { w: float, h: float },
    Empty,
}

fn area(s: Shape): float = match (s) {
    .Circle(r) => 3.0 * r * r,
    .Rect { w, h } => w * h,
    .Empty => 0,
}

for (s in [Shape.Circle(1.0), Shape.Rect { w = 2.0, h = 3.0 }, Shape.Empty]) {
    println(f"{s.name()} {area(s)}")
}
```

```output
Circle 3.0
Rect 6.0
Empty 0.0
```

## Interfaces

An interface names what a type can do. A type lists the interfaces it conforms to after `::`, several joined by
`&`, and `extend` adds one to a type from outside. A value of an interface type calls the method of what it
holds.

```lyrs
interface Speaker {
    fn sound(): string
    fn speak(): string = f"says {this.sound()}"
}

class Dog :: Speaker {
    fn sound(): string = "woof"
}

extend int :: Speaker {
    fn sound(): string = "beep " * this
}

let all: Speaker[] = [Dog { }, 2]
for (s in all) {
    println(s.speak())
}
```

```output
says woof
says beep beep 
```

## Generics

A function or type can take type parameters in `< >`; `:: [I]` says what a parameter must conform to.

```lyrs
struct Pair<A, B> {
    left: A
    right: B
}

fn largest<T :: [TotalOrder]>(xs: T[]): ?T = xs.max()

println(Pair { left = 1, right = "one" })
println(largest([3, 9, 4]))
println(largest(["pear", "apple"]) ?? "nothing")
```

```output
Pair { left = 1, right = "one" }
9
pear
```

## What differs from Lyric 5

Lyric-Script is written in Lyric 5 and reads much like it. The differences, each with the chapter of the
[specification](https://github.com/lyriclang/lyric-spec/tree/script/spec) that says it:

| Lyric-Script | Where |
|---|---|
| A line end ends a statement; `;` is allowed | [1](https://github.com/lyriclang/lyric-spec/blob/script/spec/01-lexical.md) |
| A module holds statements; an entry script runs them. `main`, if there is one, runs after them and its parameters are the command line | [4](https://github.com/lyriclang/lyric-spec/blob/script/spec/04-modules.md), [14](https://github.com/lyriclang/lyric-spec/blob/script/spec/14-cli.md) |
| One integer type, `int`, and one float type, `float`; no width types | [3](https://github.com/lyriclang/lyric-spec/blob/script/spec/03-types.md) |
| A struct is a value: a field written through a `var` stores a changed copy, and there is no `var` field or `mut fn`; a class is the mutable reference, and its methods need no `mut fn` | [3](https://github.com/lyriclang/lyric-spec/blob/script/spec/03-types.md) |
| `T[]` is the one sequence type and grows; `List<T>` names it too | [3](https://github.com/lyriclang/lyric-spec/blob/script/spec/03-types.md) |
| `var x = null` takes its type from the first use that gives one | [3](https://github.com/lyriclang/lyric-spec/blob/script/spec/03-types.md) |
| Every value prints, and structs, enums, tuples and lists compare part by part without a conformance | [5](https://github.com/lyriclang/lyric-spec/blob/script/spec/05-interfaces.md) |
| A declaration without a visibility word is seen beyond its file | [4](https://github.com/lyriclang/lyric-spec/blob/script/spec/04-modules.md) |
| What a function throws is inferred; writing `throws` is optional | [6](https://github.com/lyriclang/lyric-spec/blob/script/spec/06-errors.md) |
| Tasks run one at a time; there are no threads, locks or atomics | [10](https://github.com/lyriclang/lyric-spec/blob/script/spec/10-concurrency.md) |
| No `comptime`, no macros | [11](https://github.com/lyriclang/lyric-spec/blob/script/spec/11-metaprogramming.md) |
| Command literals `` $`git status` `` and pattern literals `re"\d+"` | [1](https://github.com/lyriclang/lyric-spec/blob/script/spec/01-lexical.md), [8](https://github.com/lyriclang/lyric-spec/blob/script/spec/08-expressions.md) |

Next: [scripts](03-scripts.md). Back: [getting started](01-start.md).
