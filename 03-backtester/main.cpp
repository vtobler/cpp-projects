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
//
// Stage 4: references 
//
// Stage 5: read prices from a CSV file (L7)
// =====================================================================



#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <fstream>

struct Bar {
    std::string date;
    double close;
};

Bar parse_line(const std::string& line) {
    std::string date = "";        // collects the characters before the comma
    std::string number = "";      // collects the characters after the comma
    bool after_comma = false;     // have we passed the comma yet?

    for (unsigned int i = 0; i < line.size(); ++i) {
        if (line[i] == ',') {
            after_comma = true;                   // 1. we've reached the comma
        }
        else if (!after_comma) {           // 2. still before the comma?
            date += line[i];
        }
        else {                    // 3. after the comma
            number += line[i];
        }
    }

    return {date, std::stod(number)};
}

 // Calculate the mean return
// PRE:  returns is not empty
// POST: returns the mean of all values

double mean(const std::vector<double>& returns){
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

double max_value(const std::vector<double>& returns){
    assert(returns.size() > 0);
    double largest = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] > largest){
            largest = returns[i];
        }
    }
    return largest;
}

double min_value(const std::vector<double>& returns){
    assert(returns.size() > 0);
    double smallest = returns[0];
    for(unsigned int i = 1; i < returns.size(); ++i){
        if (returns[i] < smallest){
            smallest = returns[i];
        }
    }
    return smallest;
}



// Calculate moving_average
// PRE:  k > 0, day < prices.size(), day + 1 >= k
// POST: returns the mean close price of the k days ending at position day
//   parameters: const std::vector<Bar>& prices, unsigned int day, unsigned int k
//   loop from position day + 1 - k up to and including day

double moving_average(const std::vector<Bar>& prices, unsigned int day, unsigned int k) {
    assert(k > 0);
    assert(day < prices.size());
    assert(day + 1 >= k);

    double sum = 0;
    for (unsigned int i = day + 1 - k; i <= day; ++i) {
        sum += prices[i].close;
    }
    return sum / k;
}

// Calculate the daily returns
// PRE:  prices has at least 2 days
// POST: returns contains one daily return for each day from position 1 on

void compute_returns(const std::vector<Bar>& prices, std::vector<double>& returns) {
    assert(prices.size() >= 2);
    for (unsigned int i = 1; i < prices.size(); ++i) {
        double r = (prices[i].close - prices[i - 1].close) / prices[i - 1].close;
        returns.push_back(r);
    }
}


int main() {
    std::vector<Bar> prices;

    // Read the prices from the CSV file
    std::ifstream file("prices.csv");
    assert(file.is_open());

    std::string line;
    std::getline(file, line);    // skip the header "date,close"
    while (std::getline(file, line)) {
        prices.push_back(parse_line(line));
    }

    for(unsigned int i = 0; i < prices.size(); ++i) {
        std::cout << prices[i].date << "  " <<  prices[i].close << "\n" ;
    }

    // Calculate the daily returns
    std::vector<double> returns;
    compute_returns(prices, returns);

    // Print the daily returns
    for (unsigned int i = 1; i < prices.size(); ++i) {
        double r = returns[i - 1];
        if (r < 0) {
            std::cout << prices[i].date << ": Price fell (-) " << r * -100 << "%" << "\n";
        }
        else {
            std::cout << prices[i].date << ": Price rose (+) " << r * 100 << "%" << "\n";
        }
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
