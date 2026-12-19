# Lexer and Recursive-Descent Parser

A lexical analyzer and recursive-descent syntax checker written in C for a small custom language. It reads a source file, tokenizes it, and reports either `Syntax Validated` or the first error with its line number.

Based on the lexer and parser examples in Sebesta, *Concepts of Programming Languages* (10th ed.), extended with a custom grammar and error reporting.

## Language features

- Assignment: `x = expr`
- Input and output: `read(x)`, `print(expr)`
- Increment and decrement: `x++`, `x--`, `++x`, `--x` (prefix forms also work inside expressions)
- Conditionals: `if (cond) { ... } elif (cond) { ... } else { ... }`
- Boolean operators: `and`, `or`, `!`
- Relational operators: `<`, `>`, `<=`, `>=`, `==`, `!=`
- Arithmetic: `+`, `-`, `*`, `/`, `%` with standard precedence and parentheses
- Integer and floating-point literals (including `.5` and `5.`)
- Statements are separated by `;`

## Grammar

```
program  -> seq
seq      -> stmt { ; stmt }
stmt     -> IDENT = expr | IDENT ++ | IDENT -- | ++IDENT | --IDENT
          | read ( IDENT )
          | print ( expr )
          | if ( cond ) { seq } else_part
else_part-> else { seq } | elif ( cond ) { seq } else_part | (empty)
cond     -> and_expr { or and_expr }
and_expr -> rel_expr { and rel_expr }
rel_expr -> ! rel_expr | expr [ relop expr ]
expr     -> term { (+|-) term }
term     -> factor { (*|/|%) factor }
factor   -> ( expr ) | INT | FLOAT | IDENT | ++IDENT | --IDENT
```

## How it works

- `front.c`: hand-written lexer that recognizes 30 token types, including two-character operators (`==`, `!=`, `<=`, `>=`, `++`, `--`). It tracks line numbers and exits with a message on unknown symbols.
- `parser.c`: one recursive function per grammar rule, with operator precedence encoded in the rule structure.
- On a syntax error, the parser prints the line number, the offending lexeme, and its token type, then exits with a non-zero code.

## Build and run

```
gcc -Wall -o parser front.c parser.c
./parser examples/valid.txt
```

## Examples

Valid input:

```
read(n);
total = 0;
if (n > 0) { total = n * 2; total++ } elif (n < 0) { total = 0 - n } else { total = 1 };
print(total)
```

Output: `Syntax Validated`

Missing semicolon (`x = 1` then `y = 2` on the next line):
`Error encounter on line 2: The next lexeme was y and the next token was IDENT`

Unknown symbol (`x = 5 @ 3;`):
`Lexical Error on line 1: Unknown symbol '@'`

## Limitations

This is a syntax validator only. It does not build a syntax tree, check types, or execute or generate code.
