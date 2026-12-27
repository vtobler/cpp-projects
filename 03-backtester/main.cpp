// =====================================================================
// Backtester for a moving-average trading strategy
// =====================================================================
// Reads daily closing prices from prices.csv, computes return
// statistics, and tests a simple strategy:
//
//   - buy  when the price closes above its k-day moving average
//   - sell when the price closes below its k-day moving average
//
// At the end it reports the trades, final value, profit,
// number of trades and maximum drawdown.
//
// Structure of this file:
//   1. Data types       Bar (one trading day), Order (one trade)
//   2. Portfolio        cash, shares and a linked list of orders
//   3. Reading data     CSV parsing, prices stored in whole cents
//   4. Statistics       returns, mean, best/worst day, moving average
//   5. Algorithms       recursive binary search, merge sort
//   6. main             report and strategy backtest
//
// Build and run (from this folder):
//   g++ main.cpp -o main && ./main
// =====================================================================

#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <fstream>


// =====================================================================
// 1. Data types
// =====================================================================

// One trading day: date, closing price, and the same price in whole cents
struct Bar {
    std::string date;
    double close;
    int cents;
};

// One trade, stored as a node of a linked list
struct Order {
    std::string date;   // day of the trade
    int price;          // price per share in cents
    int amount;         // number of shares
    bool is_buy;        // true = buy, false = sell
    Order* next;        // next order in the list (nullptr if it is the last one)
};


// =====================================================================
// 2. Portfolio
// =====================================================================
// Holds cash (in whole cents) and shares. Cash and shares are private,
// so they can only change through buy() and sell(), which refuse
// trades that are not possible.
// Every trade is recorded in a linked list of Order nodes.
// The class owns that list, so it follows the rule of three:
// destructor, copy constructor and assignment operator.

class Portfolio {
private:
    int cash;
    int shares;
    Order* first;   // most recent order (nullptr = no orders yet)

    // Deletes all orders in the list
    void clear() {
        Order* box = first;
        while (box != nullptr) {
            Order* after = box->next;
            delete box;
            box = after;
        }
        first = nullptr;
    }

    // Makes this portfolio a copy of other, with its own new order nodes
    void copy_from(const Portfolio& other) {
        cash = other.cash;
        shares = other.shares;
        first = nullptr;

        Order* last = nullptr;
        Order* box = other.first;
        while (box != nullptr) {
            Order* copy = new Order{box->date, box->price, box->amount, box->is_buy, nullptr};
            if (first == nullptr) {
                first = copy;
            }
            else {
                last->next = copy;
            }
            last = copy;
            box = box->next;
        }
    }

public:
    Portfolio(int start_cash) {
        cash = start_cash;
        shares = 0;
        first = nullptr;
    }

    Portfolio(const Portfolio& other) {
        copy_from(other);
    }

    Portfolio& operator=(const Portfolio& other) {
        if (this != &other) {
            clear();
            copy_from(other);
        }
        return *this;
    }

    ~Portfolio() {
        clear();
    }

    int get_cash() const {
        return cash;
    }

    int get_shares() const {
        return shares;
    }

    // Buys amount shares at price (in cents). Returns false if there is not enough cash.
    bool buy(const std::string& date, int price, int amount) {
        int cost = price * amount;
        if (cost > cash) {
            return false;
        }
        cash -= cost;
        shares += amount;
        first = new Order{date, price, amount, true, first};
        return true;
    }

    // Sells amount shares at price (in cents). Returns false if there are not enough shares.
    bool sell(const std::string& date, int price, int amount) {
        if (amount > shares) {
            return false;
        }
        cash += price * amount;
        shares -= amount;
        first = new Order{date, price, amount, false, first};
        return true;
    }

    // Prints all orders, most recent first
    void print_orders() const {
        Order* box = first;
        while (box != nullptr) {
            std::cout << box->date << " ";
            if (box->is_buy) {
                std::cout << "buy ";
            }
            else {
                std::cout << "sell ";
            }
            std::cout << box->amount << "\n";
            box = box->next;
        }
    }

    // Returns the number of orders
    int count_orders() const {
        int count = 0;
        Order* box = first;
        while (box != nullptr) {
            count += 1;
            box = box->next;
        }
        return count;
    }
};


// =====================================================================
// 3. Reading data and money in whole cents
// =====================================================================
// Money is stored as whole cents (int) instead of double, because
// double cannot store values like 0.1 exactly and small errors add up.

// PRE:  price >= 0
// POST: returns the price in whole cents, rounded (e.g. 185.64 -> 18564)
int to_cents(double price) {
    return int(price * 100 + 0.5);   // + 0.5 turns cutting off into rounding
}

// PRE:  line has the form "date,close", e.g. "2024-01-02,185.64"
// POST: returns a Bar with that date, close and cents
Bar parse_line(const std::string& line) {
    std::string date = "";        // characters before the comma
    std::string number = "";      // characters after the comma
    bool after_comma = false;     // has the comma been passed?

    for (unsigned int i = 0; i < line.size(); ++i) {
        if (line[i] == ',') {
            after_comma = true;
        }
        else if (!after_comma) {
            date += line[i];
        }
        else {
            number += line[i];
        }
    }

    double price = std::stod(number);
    return {date, price, to_cents(price)};
}

// POST: prints an amount of cents as dollars.cents (e.g. 18505 -> 185.05, -250 -> -2.50)
void print_money(int cents) {
    if (cents < 0) {
        std::cout << "-";
        cents = -cents;
    }
    std::cout << cents / 100 << ".";
    if (cents % 100 < 10) {
        std::cout << "0";
    }
    std::cout << cents % 100;
}


// =====================================================================
// 4. Statistics
// =====================================================================

// PRE:  prices has at least 2 days
// POST: returns contains one daily return for each day from position 1 on
void compute_returns(const std::vector<Bar>& prices, std::vector<double>& returns) {
    assert(prices.size() >= 2);
    for (unsigned int i = 1; i < prices.size(); ++i) {
        double r = (prices[i].close - prices[i - 1].close) / prices[i - 1].close;
        returns.push_back(r);
    }
}

// PRE:  values is not empty
// POST: returns the mean of all values
double mean(const std::vector<double>& values) {
    assert(values.size() > 0);
    double sum = 0;
    for (unsigned int i = 0; i < values.size(); ++i) {
        sum += values[i];
    }
    return sum / values.size();
}

// PRE:  values is not empty
// POST: returns the largest value
double max_value(const std::vector<double>& values) {
    assert(values.size() > 0);
    double largest = values[0];
    for (unsigned int i = 1; i < values.size(); ++i) {
        if (values[i] > largest) {
            largest = values[i];
        }
    }
    return largest;
}

// PRE:  values is not empty
// POST: returns the smallest value
double min_value(const std::vector<double>& values) {
    assert(values.size() > 0);
    double smallest = values[0];
    for (unsigned int i = 1; i < values.size(); ++i) {
        if (values[i] < smallest) {
            smallest = values[i];
        }
    }
    return smallest;
}

// PRE:  k > 0, day < prices.size(), day + 1 >= k
// POST: returns the mean close price of the k days ending at position day
double moving_average(const std::vector<Bar>& prices, unsigned int day, unsigned int k) {
    assert(k > 0);
    assert(day < prices.size());
    assert(day + 1 >= k);   // written without subtraction to avoid the unsigned trap

    double sum = 0;
    for (unsigned int i = day + 1 - k; i <= day; ++i) {
        sum += prices[i].close;
    }
    return sum / k;
}


// =====================================================================
// 5. Algorithms
// =====================================================================

// Recursive binary search for a date.
// PRE:  prices is sorted by date (oldest first)
// POST: returns the position of the day with that date, or -1 if it is not there
int find_date(const std::vector<Bar>& prices, const std::string& wanted, int low, int high) {
    if (low > high) {
        return -1;                                      // empty range: not found
    }
    int n = (low + high) / 2;

    if (prices[n].date == wanted) {
        return n;
    }
    else if (wanted < prices[n].date) {
        return find_date(prices, wanted, low, n - 1);   // search the left half
    }
    else {
        return find_date(prices, wanted, n + 1, high);  // search the right half
    }
}

// PRE:  a and b are each sorted (smallest first)
// POST: returns one sorted list with all elements of a and b
std::vector<double> merge(const std::vector<double>& a, const std::vector<double>& b) {
    std::vector<double> result;
    unsigned int i = 0;     // next element of a
    unsigned int j = 0;     // next element of b

    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) {
            result.push_back(a[i]);
            ++i;
        }
        else {
            result.push_back(b[j]);
            ++j;
        }
    }
    while (i < a.size()) {      // leftovers in a
        result.push_back(a[i]);
        ++i;
    }
    while (j < b.size()) {      // leftovers in b
        result.push_back(b[j]);
        ++j;
    }
    return result;
}

// Recursive merge sort.
// POST: returns the values sorted from smallest to largest
std::vector<double> merge_sort(const std::vector<double>& values) {
    if (values.size() <= 1) {
        return values;          // 0 or 1 element: already sorted
    }

    unsigned int n = values.size() / 2;
    std::vector<double> left;
    std::vector<double> right;
    for (unsigned int i = 0; i < values.size(); ++i) {
        if (i < n) {
            left.push_back(values[i]);
        }
        else {
            right.push_back(values[i]);
        }
    }

    std::vector<double> sorted_left = merge_sort(left);
    std::vector<double> sorted_right = merge_sort(right);
    return merge(sorted_left, sorted_right);
}

// PRE:  values is not empty
// POST: returns the median (middle value of the sorted list,
//       or the mean of the two middle values if the size is even)
double median(const std::vector<double>& values) {
    assert(values.size() > 0);
    std::vector<double> sorted = merge_sort(values);
    unsigned int mid = sorted.size() / 2;
    if (sorted.size() % 2 == 1) {
        return sorted[mid];
    }
    return (sorted[mid - 1] + sorted[mid]) / 2;
}


// =====================================================================
// 6. main: report and strategy backtest
// =====================================================================

int main() {
    // ----- Read the data -----
    std::vector<Bar> prices;
    std::ifstream file("prices.csv");
    assert(file.is_open());

    std::string line;
    std::getline(file, line);    // skip the header "date,close"
    while (std::getline(file, line)) {
        prices.push_back(parse_line(line));
    }
    assert(prices.size() >= 2);

    std::cout << "=== Data ===\n";
    std::cout << prices.size() << " trading days from " << prices[0].date
              << " to " << prices[prices.size() - 1].date << "\n";
    std::cout << "First close: ";
    print_money(prices[0].cents);
    std::cout << "\nLast close:  ";
    print_money(prices[prices.size() - 1].cents);
    std::cout << "\n";

    // Look up a date with binary search
    std::string lookup = "2024-01-16";
    int pos = find_date(prices, lookup, 0, prices.size() - 1);
    std::cout << "Close on " << lookup << ": ";
    if (pos == -1) {
        std::cout << "not found\n";
    }
    else {
        print_money(prices[pos].cents);
        std::cout << "\n";
    }

    // ----- Daily return statistics -----
    std::vector<double> returns;
    compute_returns(prices, returns);

    std::cout << "\n=== Daily returns ===\n";
    std::cout << "Mean:   " << mean(returns) * 100 << "%\n";
    std::cout << "Median: " << median(returns) * 100 << "%\n";
    std::cout << "Best:   " << max_value(returns) * 100 << "%\n";
    std::cout << "Worst:  " << min_value(returns) * 100 << "%\n";

    // ----- Strategy backtest -----
    const int start_cash = 100000;   // 1000.00
    const unsigned int k = 3;        // window of the moving average

    Portfolio strategy(start_cash);
    int peak = 0;                    // highest portfolio value so far (cents)
    double max_drawdown = 0;         // worst drop from a peak (fraction)

    std::cout << "\n=== Strategy: close vs. " << k << "-day moving average ===\n";

    for (unsigned int i = k - 1; i < prices.size(); ++i) {
        int price = prices[i].cents;
        double average = moving_average(prices, i, k);

        if (prices[i].close > average && strategy.get_shares() == 0) {
            int amount = strategy.get_cash() / price;
            strategy.buy(prices[i].date, price, amount);
            std::cout << prices[i].date << ": buy " << amount << "\n";
        }
        else if (prices[i].close < average && strategy.get_shares() > 0) {
            int amount = strategy.get_shares();
            strategy.sell(prices[i].date, price, amount);
            std::cout << prices[i].date << ": sell " << amount << "\n";
        }

        // Drawdown: how far is today's value below the highest value so far?
        int value = strategy.get_cash() + strategy.get_shares() * price;
        if (value > peak) {
            peak = value;
        }
        double drawdown = double(peak - value) / peak;
        if (drawdown > max_drawdown) {
            max_drawdown = drawdown;
        }
    }

    // ----- Results -----
    int last_price = prices[prices.size() - 1].cents;
    int final_value = strategy.get_cash() + strategy.get_shares() * last_price;
    int profit = final_value - start_cash;

    std::cout << "\n=== Results ===\n";
    std::cout << "Start value:  ";
    print_money(start_cash);
    std::cout << "\nFinal value:  ";
    print_money(final_value);
    std::cout << "\nProfit:       ";
    print_money(profit);
    std::cout << " (" << double(profit) / start_cash * 100 << "%)\n";
    std::cout << "Trades:       " << strategy.count_orders() << "\n";
    std::cout << "Max drawdown: " << max_drawdown * 100 << "%\n";

    return 0;
}
