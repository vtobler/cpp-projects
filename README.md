# cpp-projects

C++ projects from my first semester of mathematics at ETH Zurich.
Each project applies material from the course *Informatik für Mathematiker
und Physiker*: functions, vectors, references, structs, strings, recursion,
classes, pointers and dynamic memory.

## Projects

### 03-backtester ✅
A backtester for a moving-average trading strategy.

The program reads daily closing prices from a CSV file and tests a simple rule:
buy when the price closes above its 3-day moving average, sell when it closes
below. It reports the trades, final value, profit, number of trades and
maximum drawdown, plus statistics of the daily returns (mean, median, best and
worst day).

What it uses:
- `struct`s for trading days and trades, prices read from a CSV file
- money stored as whole cents (`int`) to avoid floating-point errors
- functions with pre- and postconditions checked by `assert`
- `const` references to avoid copying large data
- recursive binary search (look up a date) and recursive merge sort (median)
- a `Portfolio` class with private data that refuses impossible trades
- a linked list of orders built with pointers, `new` and `delete`
- the rule of three (destructor, copy constructor, assignment operator)

Example output (on the sample data):
```
=== Results ===
Start value:  1000.00
Final value:  1044.70
Profit:       44.70 (4.47%)
Trades:       5
Max drawdown: 0.817937%
```

Note: `prices.csv` contains sample data for testing (partly invented), not a
real price history, so the result says nothing about real markets. The program
reads any file with lines of the form `date,close`, so real data can be
dropped in.

Possible next steps: real historical data, comparison with buy-and-hold,
different window sizes, transaction costs.

### 01-price-stats ✅
Simple statistics for a list of stock prices: maximum, minimum, average,
and the best profit from a single buy and sell.

### 02-primes 🚧
Number theory: primality test, list of divisors, greatest common divisor.
Next: Euclid's algorithm, Sieve of Eratosthenes, prime factorisation.

### exercises
Small practice programs from the course (structs, pointers), kept separate
from the projects.

## How to run
```
cd 03-backtester
g++ main.cpp -o main && ./main
```

## How this was built
All code is typed and tested by me. I use Claude as a tutor: it explains new
concepts, gives me the structure of each step, and reviews my code.
