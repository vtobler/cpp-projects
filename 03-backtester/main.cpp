// =====================================================================
// 03-backtester: a C++ backtester for a simple trading strategy
// =====================================================================
// Goal of the whole project:
//   Test a moving-average trading strategy on historical price data
//   and report profit, maximum drawdown and number of trades.
//
// Stage 1: store price data and print it
//   Goal: save 5 trading days (date + closing price) in a vector
//         of a custom type Bar, and print them line by line.
//
// Stage 2: daily returns, mean, best and worst day
//
// Stage 3: functions
// =====================================================================



#include <iostream>
#include <string>
#include <vector>
#include <cassert>

struct Bar {
    std::string date;
    double close;
};

 // Calculate the mean return
// PRE:  returns is not empty
// POST: returns the mean of all values

double mean(std::vector<double> returns){
    assert(returns.size() > 0);
    double sum = 0;
    for(unsigned int i = 0; i < returns.size(); ++i) {
        sum += returns[i];
    }

    return sum / returns.size();  
}

// Calculate max_value and min_value 
// PRE:  returns is not empty
// POST: returns the largest / smallest value

double max_value(std::vector<double> returns){
    assert(returns.size() > 0);
    double largest = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] > largest){
            largest = returns[i];
        }
    }
    return largest;
}

double min_value(std::vector<double> returns){
    assert(returns.size() > 0);
    double smallest = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] < smallest){
            smallest = returns[i];
        }
    }
    return smallest;
}



// Task 11: moving_average (L4, L5)
// PRE:  k > 0, day < prices.size(), day + 1 >= k
// POST: returns the mean close price of the k days ending at position day
//   parameters: std::vector<Bar> prices, unsigned int day, unsigned int k
//   loop from position day + 1 - k up to and including day

double moving_average(std::vector<Bar> prices, unsigned int day, unsigned int k) {
    assert(k > 0);
    assert(day < prices.size());
    assert(day + 1 >= k);

    double sum = 0;
    for (unsigned int i = day + 1 - k; i <= day; ++i) {
        sum += prices[i].close;
    }
    return sum / k;
}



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
    double m = mean(returns); 
    std::cout << "The price moved about " << m * 100 << "%" << " on a typical day." << "\n"; 

    // Print the best and worst day
    double b = max_value(returns);
    std::cout << "Best day: " << b * 100 << "%" << "\n";

    double w = min_value(returns);
    std::cout << "Worst day: " << w * 100 << "%" << "\n";

        // 3-day moving average for every day from position 2 on
    for (unsigned int i = 2; i < prices.size(); ++i) {
        std::cout << prices[i].date << "  3-day average: " << moving_average(prices, i, 3) << "\n";
    }

    return 0;
}
