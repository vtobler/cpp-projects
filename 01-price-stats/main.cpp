// Price statistics: simple analysis of a list of stock prices.


#include <iostream>
#include <vector>
#include <cassert>

// Returns the highest price in the list.
int maximum(const std::vector<int>& prices) {
    assert(prices.size() != 0);
    int biggest = prices[0];
    for (unsigned int i=1; i<prices.size(); ++i){
        if (prices[i] > biggest) {
            biggest = prices[i];
        }
    }
    return biggest;
}

// Returns the lowest price in the list.
int minimum(const std::vector<int>& prices) {
    assert(prices.size() != 0);
    int smallest = prices[0];
    for (unsigned int i=1; i<prices.size(); ++i){
        if (prices[i] < smallest) {
            smallest = prices[i];
        }
    }
    return smallest;
}

// Returns the average price (as a double, so decimals are kept).
double average(const std::vector<int>& prices){
    assert(prices.size() != 0);
    double sum = prices[0];
    for (unsigned int i=1; i<prices.size(); ++i){
        sum += prices[i];
    }
    return sum / prices.size();
}

// Returns the maximum profit from buying once and selling once later.
// Goes through the days once, remembering the cheapest price so far
// and the best profit so far. Returns 0 if no profit is possible.
int profit(const std::vector<int>& prices) {
    assert(prices.size() != 0);
    int cheapest = prices[0];
    int best_profit = 0;
    int today_profit = 0;

    for (unsigned int i=1; i<prices.size(); ++i){
        // step 1: update cheapest
        if (prices[i] < cheapest) {
            cheapest = prices[i];
        }
        // step 2: profit if I sell today
        today_profit = prices[i] - cheapest;
        // step 3: update best profit
        if (today_profit > best_profit) {
            best_profit = today_profit;
        }
    }
    return best_profit;
}

int main() {
    std::vector<int> prices = {100, 102, 98, 105, 101};

    std::cout << "Maximum: " << maximum(prices) << "\n";
    std::cout << "Minimum: " << minimum(prices) << "\n";
    std::cout << "Average: " << average(prices) << "\n";
    std::cout << "Max profit: " << profit(prices) << "\n";

    return 0;
}