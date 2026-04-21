# Automated-Logical-Reasoning-System-ALRS-
# Automated Logical Reasoning System (ALRS)

## Description

The Automated Logical Reasoning System (ALRS) is a C++ console-based application designed to analyze propositional logic expressions. It provides tools for generating truth tables, validating logical arguments, and checking logical equivalence between expressions.

---

## Features

### 1. Truth Table Generator

* Accepts a propositional logic expression as input
* Uses tokenization and the Shunting-Yard algorithm for parsing
* Automatically detects all variables in the expression
* Generates a complete truth table for all possible combinations
* Supports saving output as:

  * TXT (human-readable format)
  * CSV (spreadsheet-compatible format)

---

### 2. Argument Validator

* Validates logical arguments with multiple premises and a conclusion
* Evaluates all possible truth combinations
* Determines whether the argument is valid or invalid
* Displays counterexamples when the argument is invalid
* Output can be saved as TXT or CSV

---

### 3. Equivalence Checker

* Compares two logical expressions
* Evaluates both expressions across all variable combinations
* Identifies whether they are logically equivalent
* Highlights differences where results do not match
* Supports TXT and CSV export

---

### 4. File Saving Options

* TXT format:

  * Clean, human-readable output
  * Includes timestamp and formatted results
* CSV format:

  * Comma-separated values
  * Easy to import into spreadsheet software (Excel, Google Sheets)

---

## Concepts Used

* Tokenization
* Shunting-Yard Algorithm
* Expression Evaluation
* Arrays and Data Structures
* Loops and Conditional Logic
* File Handling (TXT and CSV)

---

## Known Limitations

* Only single-letter uppercase variables (A–Z) are supported
* Valid operators:

  * `!` (NOT)
  * `&` (AND)
  * `|` (OR)
  * `>` (IMPLIES)
  * `=` (EQUIVALENT)
* Expressions must have properly balanced parentheses
* Invalid syntax (e.g., consecutive operators) will result in errors

---

## How to Compile and Run

### Using g++

```bash
g++ alrs.cpp -o alrs
./alrs
```

### Using IDEs

You can also compile and run the program using:

* Dev-C++
* Code::Blocks
* Visual Studio

---

## Example Use Cases

* Generating truth tables for logical expressions
* Checking validity of arguments in discrete mathematics
* Comparing logical expressions for equivalence

---

## Future Improvements

* Support for multi-letter variables
* Improved error handling and validation
* Graphical User Interface (GUI)
* Support for more logical operators

---

## Author

* Your Name
