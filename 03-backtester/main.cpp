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



#include <iostream>
#include <string>
#include <vector>

struct Bar {
    std::string date;
    double close;
};

int main() {
    std::vector<Bar> prices;
    prices.push_back ({"2024-01-02", 185.64});
    prices.push_back ({"2024-01-03", 184.25});
    prices.push_back ({"2024-01-04", 181.91});
    prices.push_back ({"2024-01-05", 181.18});
    prices.push_back ({"2024-01-08", 185.56});

    for(unsigned int i = 0; i < prices.size(); ++i) {
        std::cout << prices[i].date << "  " <<  prices[i].close << "\n" ;
    }
    return 0;
}