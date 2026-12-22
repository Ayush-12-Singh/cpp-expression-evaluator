# C++ Scientific Expression Evaluator

A modular, interactive **C++14 Scientific Expression Evaluator** built as a Data Structures & Algorithms (DSA) and Object-Oriented Programming (OOP) portfolio project. It tokenizes raw mathematical expressions, converts infix notation to postfix (Reverse Polish Notation) using Dijkstra's **Shunting-Yard algorithm**, and evaluates expressions with a stack-based evaluator, symbol table, and persistent file history.

---

## Features

- **Lexical Analysis (`Tokenizer`)**: Splits raw expressions into typed tokens (`NUMBER`, `OPERATOR`, `IDENTIFIER`, `ASSIGN`, `LEFT_PAREN`, `RIGHT_PAREN`) while ignoring whitespace and rejecting malformed decimals or invalid characters.
- **Shunting-Yard Parser (`Parser`)**:
  - Converts infix tokens to postfix (RPN) using `std::stack`.
  - Handles operator precedence and associativity (including right-associative `^`).
  - Supports unary `+` and `-` (e.g., `-5`, `-(2 + 3)`, `-2^2 == -4`, `2^-2 == 0.25`, `--5 == 5`).
  - Detects syntax errors such as mismatched parentheses, empty parentheses, missing operands, and missing operators.
- **Postfix Evaluator (`Evaluator`)**:
  - Stack-based RPN evaluation supporting `+`, `-`, `*`, `/`, `%`, `^`.
  - Scientific functions: `sin`, `cos`, `tan`, `sqrt`, `log`, `ln`, `log10`, `abs`, `exp`, `floor`, `ceil`.
  - Built-in constants: `pi`, `e`.
  - User-defined variables (`x = 5 + 2`) and automatic `ans` tracking via `std::unordered_map<std::string, double>`.
  - Runtime checks for division/modulo by zero, negative `sqrt`, non-positive `log`, undefined variables, and reserved identifiers.
- **Persistent History (`HistoryManager`)**:
  - Saves evaluated expressions to `history.txt` and reloads them on startup.
  - Supports `history`, `vars`, `clear`, `clear vars`, `help`, and `exit` / `quit`.

---

## Project Structure

```text
cpp_expression_evaluator/
├── include/
│   ├── tokenizer.h       # TokenType, Token, and Tokenizer interface
│   ├── parser.h          # Shunting-Yard infix-to-postfix Parser
│   ├── evaluator.h       # Postfix Evaluator, functions, constants, variables
│   └── history.h         # Persistent history file manager
├── src/
│   ├── tokenizer.cpp
│   ├── parser.cpp
│   ├── evaluator.cpp
│   ├── history.cpp
│   └── main.cpp          # Interactive CLI REPL
├── tests/
│   └── test_evaluator.cpp
├── .gitignore
└── README.md
```

---

## Build & Run

Compiled and tested with MinGW `g++` (C++14, `-Wall -Wextra`):

```powershell
# Build the calculator
g++ -std=c++14 -Wall -Wextra -Iinclude src/main.cpp src/tokenizer.cpp src/parser.cpp src/evaluator.cpp src/history.cpp -o calc.exe

# Run the interactive CLI
.\calc.exe
```

### Run Automated Tests

```powershell
g++ -std=c++14 -Wall -Wextra -Iinclude tests/test_evaluator.cpp src/tokenizer.cpp src/parser.cpp src/evaluator.cpp src/history.cpp -o test_runner.exe
.\test_runner.exe
```

---

## Example Session

```text
=== C++ Scientific Expression Evaluator ===
Type an expression, 'help', or 'exit' to quit.

calc> 12.5 + 4 * (2 - 1)
= 16.5
calc> -2^2 + sin(pi / 2)
= -3
calc> r = 5
= 5
calc> pi * r^2
= 78.5398163397
calc> ans / 2
= 39.2699081699
calc> vars
  ans = 39.2699081699
  r = 5
calc> history
  1. 12.5 + 4 * (2 - 1) = 16.5
  2. -2^2 + sin(pi / 2) = -3
  3. r = 5 = 5
  4. pi * r^2 = 78.5398163397
  5. ans / 2 = 39.2699081699
calc> exit
Goodbye!
```
