#include <iostream>
#include <vector>
#include <cassert>

int maximum(const std::vector<int>& prices) {
    // TODO 1: assert for empty list
    assert(prices.size() != 0);
    // TODO 2: variable for "biggest so far"
    int biggest = prices[0];
    // TODO 3: loop over all prices, update if bigger
    for (unsigned int i=1; i<prices.size(); ++i){
        if (prices[i] > biggest) {
             biggest = prices[i];
        }
    }
    // TODO 4: return the result
    return biggest;
}

int minimum (const std::vector<int>& prices) {
    assert(prices.size() != 0);
    int smallest = prices[0];
    for (unsigned int i=1; i<prices.size(); ++i){
        if (prices[i] < smallest) {
             smallest = prices[i];
        }
    }
    return smallest;
}

double average (const std::vector<int>& prices){
    assert(prices.size() != 0);
    double sum = prices[0];
    for (unsigned int i=1; i<prices.size(); ++i){
        sum += prices[i];
    }
    return sum / prices.size();
}

int profit (const std::vector<int>& prices) {
    assert(prices.size() != 0);
    for (unsigned int i=1; i<prices.size(); ++i){
        if (prices[i+1] < prices[i]) {
        }
    }
    return 0;
}


int main() {
    std::vector<int> prices = {100, 102, 98, 105, 101};

    std::cout << "Maximum: " << maximum(prices) << "\n";
    std::cout << "Minimum: " << minimum(prices) << "\n";
    std::cout << "Average: " << average(prices) << "\n";

    return 0;
}