---
title: Tiny Calculator
description: Small and simple symbolic calculator written in C
author: Copyright NC-BY Yassin Achengli (c) 2026
---

# -Tiny Calc-

^^^^^^^
(o-o): Here will be a logo or something.
^^^^^^^

Small symbolic expression calculator. My wish is to use it to build a simple calculator
for embedded systems.

## About agent programming

I used agentic programming for extended parsing algorithms but logic was verified before
commit being sure that is comprehensive.

Code structure, syntax hierarchy and steps to be done for each method and instance was 
precisely decided by me.

## More an academic projet rather than something serious

This is not a deep elaborated project, it is more an academic project for me to learn in
depth how a grammar works to model a language parser.

Take care using it, maybe worth it for embedded systems but I have to try...

## How it works?

A line of TinyCalc goes through three steps: the lexer cuts the text into tokens, the
parser turns those tokens into a tree, and the evaluator walks that tree and gives you
a result.

### The lexer

The lexer reads one line and fills a token list. Spaces and tabs are skipped. A newline
ends the line.

What it can see:

- numbers, like `12` or `3.5`
- names, like `x` or `foo_2`
- functions, when a name is followed by `(`, like `sin(`
- operators: `+ - * / ^ = :`
- parentheses and commas: `( ) ,`

Each token keeps its type, the original text, a position, and a column. Numbers also
keep their value. The list always ends with an `EOF` token, and the array itself ends
with `NULL`.

`=` is the equation operator. `:` is the assignment operator. They are not `==` or `:=`.

Call `token_init` before `lex`, and `token_clean` when you are done.

### The parser

The parser is a recursive-descent parser. Each grammar rule has its own function. It
reads the token list from left to right and builds a tree of `node_t` nodes.

The grammar is:

```
input   := assign | eq | expr
assign  := symb ':' expr
eq      := expr '=' expr
expr    := term (('+'|'-') term)*
term    := power (('*'|'/') power)*
power   := unary ('^' power)?
unary   := '-' unary | prim
prim    := ATOM | SYMB | FUNC '(' args ')' | '(' expr ')'
args    := expr (',' expr)* | void
```

`parse` is the entry point. It asks `parse_input` what kind of line this is:

- if the line starts with a name and `:`, it is an assignment
- otherwise it tries an equation, because an equation is just two expressions with `=`
- if that fails, it goes back and parses a normal expression

`^` is right-associative, so `2^3^2` is `2^(3^2)`. Unary minus is only `-`.
Supported functions are `sin`, `cos`, `tan`, `sqrt`, `log`, and `exp`.
After a successful parse, leftover tokens are an error. Free the tree with `node_clean`.

### The evaluator

The evaluator walks the tree and returns a new tree. You free that result with
`node_clean`.

It keeps a small context of symbols. `x : a+1` stores the expression, not a number.
If `a` is still unknown, `x` stays symbolic and prints as `(+ a 1)`. Once `a` has a
value, the same `x` can reduce to a number.

When both sides of an operation are numbers, the evaluator computes the result.
Functions do the same when their argument is a number. Division by zero, `sqrt` of a
negative, and `log` of a non-positive value fail.

An equation only works when both sides become numbers. It returns `1` if they are
equal, `0` if they are not. It does not solve for unknowns.

`node_print` prints a number, a name, or a symbolic tree.

### How to integrate with other projects with cmake

TinyCalc builds as the static library `tiny_calc.a`. A parent project can add this
folder, or include `library.cmake`, then link the target:

```cmake
add_subdirectory(path/to/tiny_calc)
target_link_libraries(my_app PRIVATE tiny_calc)
```

Or, if you prefer to include the library file yourself:

```cmake
include(path/to/tiny_calc/library.cmake)
target_link_libraries(my_app PRIVATE tiny_calc)
```

Before including it, the parent can set:

- `TINY_CALC_OPTS_FILE`: path to a custom `tiny_calc_opts.h`
- `TINY_CALC_COMPILE_OPTIONS`: extra compiler flags
- `TINY_CALC_COMPILE_DEFINITIONS`: extra compile definitions

If `TINY_CALC_OPTS_FILE` is not set, CMake copies `tiny_calc_opts_template.h` into the
build directory as `tiny_calc_opts.h`. Include `eval.h` (or the header you need) and
link `tiny_calc`. The library already links `libm`.

### Some examples

The example program lives in `example/tiny_calc.c`. It is one binary with two modes:

- with no arguments, it opens a REPL
- with a script path, it runs that file line by line

A few sample scripts are in `example/tinYScripts/`.

#### How to build it

From the project root:

```sh
cmake -S . -B build
cmake --build build
```

That produces `build/tiny_calc.a` and the example binary `build/example/tiny_calc`.
Examples are built only when TinyCalc is the top-level CMake project.

Open the REPL:

```sh
./build/example/tiny_calc
```

Type expressions at `> `. `quit`, `exit`, or end of input close the session.

Run a script:

```sh
./build/example/tiny_calc example/tinYScripts/arithmetic.tcalc
```

#### TinyCalc scripts

A TinyCalc script is a text file. The usual extension is `.tcalc`. Each non-empty line
is one statement. Blank lines are ignored. A line that starts with `#` is a comment.

The sample scripts:

- `arithmetic.tcalc`: precedence, parentheses, powers, unary minus
- `symbols.tcalc`: assignment and symbolic values
- `functions.tcalc`: `sin`, `cos`, `sqrt`, `exp`
- `equation.tcalc`: numeric equation checks

Example session with `symbols.tcalc`:

```
x : a + 1
x
a : 3
x
x * 2
```

prints:

```
(+ a 1)
(+ a 1)
3
4
8
```

If a line fails, the runner prints the line number and stops.
