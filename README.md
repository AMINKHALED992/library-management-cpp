# Library Management System (C++ OOP)

A small console program that models a library, written to practice object-oriented programming in C++17.

## OOP concepts used
- **Abstraction / inheritance:** abstract base class `Item` with subclasses `Book`, `Magazine`, `DVD`.
- **Polymorphism:** each subclass overrides `kind()`, `loanDays()` and `lateFeePerDay()` (Book 21 days / $0.50, Magazine 7 / $0.25, DVD 3 / $1.00).
- **Encapsulation:** private/protected data with public methods; `Member` limits borrowing to 3 items.
- **Exceptions:** custom `LibraryError` for unknown ids, double borrowing, limit reached, invalid returns.
- **Modern C++:** `unique_ptr` ownership, STL containers (`vector`, `map`) and algorithms.

## How to run
```bash
make        # compiles with g++ -std=c++17 and runs
```
Expected output is in `run_output.txt` (the demo in `main()` borrows items, triggers errors on purpose and charges a late fee).

Tested with g++ on Linux, no warnings with `-Wall -Wextra`.

## Limits
Console demo only: no file storage or user input; late days are passed in by hand instead of using real dates.
