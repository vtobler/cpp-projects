// =====================================================================
// 03-backtester: a C++ backtester for a simple trading strategy
// =====================================================================
// Goal of the whole project:
//   Test a moving-average trading strategy on historical price data
//   and report profit, maximum drawdown and number of trades.
//
// Stage 1 (this stage): store price data and print it
//   Goal: save 5 trading days (date + closing price) in a vector
//         of a custom type Bar, and print them line by line.
//
//   Expected output:
//     2024-01-02  185.64
//     2024-01-03  184.25
//     2024-01-04  181.91
//     2024-01-05  181.18
//     2024-01-08  185.56
// =====================================================================

// Task 1: includes (L1)
//   <iostream> for printing, <string> for the date, <vector> for the list


// Task 2: struct Bar (L9)
//   one "box" per trading day with two members:
//     date  -> std::string
//     close -> double
//   don't forget the ; after the closing }

# include <iostream>
# include <string>
# include <vector>


int main() {
    // Task 3: empty list of trading days (L6)
    //   a std::vector<Bar> called prices


    // Task 4: add the 5 trading days with push_back (L6)
    //   2024-01-02  185.64
    //   2024-01-03  184.25
    //   2024-01-04  181.91
    //   2024-01-05  181.18
    //   2024-01-08  185.56


    // Task 5: print every day (L3, L9)
    //   for loop from i = 0 to prices.size()
    //   each line: date, two spaces, close, then "\n"


    return 0;
}