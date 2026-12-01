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

int main() {
    std::vector<int> prices = {100, 102, 98, 105, 101};

    std::cout << "Maximum: " << maximum(prices) << "\n";

    return 0;
}