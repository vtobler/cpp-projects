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
// Stage 2: daily returns, mean, best and worst day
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

    // Calculate daily return and put them in a list
    double daily_return;
    std::vector<double> returns;
    for(unsigned int i = 1; i < prices.size(); ++i) {
        daily_return = (prices[i].close - prices[i - 1].close) / prices[i - 1].close; 
        if(daily_return < 0) {
            std::cout << prices[i].date << ":" << " " << "Price fell (-) " << daily_return * -100 << "%" << "\n";
        }
        else {
            std::cout << prices[i].date << ":" << " " << "Price rose (+) " << daily_return * 100 << "%" << "\n";
        }
        returns.push_back(daily_return);
    }

    // Calculate the mean return
    double sum = 0;
    for(unsigned int i = 0; i < returns.size(); ++i) {
        sum += returns[i];
    }

    double mean = sum / returns.size(); 
    std::cout << "The price moved about " << mean * 100 << "%" << " on a typical day." << "\n"; 

    // Print the best and worst day
    double best_day = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] > best_day){
            best_day = returns[i];
        }
    }
    std::cout << "Best day: " << best_day * 100 << "%" << "\n";

    double worst_day = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] < worst_day){
            worst_day = returns[i];
        }
    }
    std::cout << "Worst day: " << worst_day * 100 << "%" << "\n";

    return 0;
}
