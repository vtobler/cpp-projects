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
//
// Stage 6: money as whole cents
//
// Stage 7a: recursion and binary search
//
// Stage 7b: merge sort
//
// Stage 8: a portfolio class
//
// Stage 9: a linked list of orders
//
// Stage 10: rule of three (destructor, copying)
// =====================================================================



#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <fstream>

struct Bar {
    std::string date;
    double close;
    int cents;
};

struct Order {
    std::string date; // date of order
    int price;        // in cents
    int amount;       // number of shares
    bool is_buy;      // true = buy, false = sell
    Order* next;      // house number of the next order (or nullptr)
};



// A portfolio: how much cash and how many shares you own
// cash is stored in whole cents (e.g. 100000 = 1000.00)
// cash and shares are private, so they can only change through the class's own functions

class Portfolio {
private:
    int cash;
    int shares;
    Order* first;

    void clear() {
        Order* box = first;
        while (box != nullptr){
            Order* after = box -> next;
            delete box;
            box = after;
        }
        first = nullptr;
    }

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

    ~Portfolio() {
        clear();
    }

    Portfolio& operator=(const Portfolio& other) {
        if (this != &other) {
            clear();
            copy_from(other);
        }
        return *this;
    }

    Portfolio(const Portfolio& other) {
        copy_from(other);
    }

    int get_cash() const {
        return cash;
    }

    int get_shares() const {
        return shares;
    }

    bool buy(const std::string& date, int price, int amount) { 
        int cost = price * amount;
        if (cost > cash){
            return false;
        }
        else{
            cash -= cost;
            shares += amount;
            first = new Order{date, price, amount, true, first};
            return true;
        }
    }

    bool sell(const std::string& date, int price, int amount) {
        int gain = price * amount;
        if (amount > shares){
            return false;
        }
        else{
            cash += gain;
            shares -= amount;
            first = new Order{date, price, amount, false, first};
            return true;
        }
    }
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
};

// Calculate to_cents
// PRE:  price >= 0
// POST: returns the price in whole cents, rounded (e.g. 185.64 -> 18564)

int to_cents(double price){
    return int(price * 100 + 0.5); 
 }

// Turn one CSV line into a Bar
// PRE:  line has the form "date,close", e.g. "2024-01-02,185.64"
// POST: returns a Bar with that date, close and cents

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

    double price = std::stod(number);
    return {date, price, to_cents(price)};
}

// Calculate print_money
// PRE:  cents >= 0
// POST: prints the amount as dollars.cents (e.g. 18505 -> 185.05)

void print_money(int cents) {
    std::cout << cents / 100 << ".";
    if (cents % 100 < 10) {
        std::cout << "0";
    }
    std::cout << cents % 100;
}

// Find the position of a date with binary search (recursive)
// PRE:  prices is sorted by date (oldest first)
// POST: returns the position of the day with that date, or -1 if it is not there

int find_date(const std::vector<Bar>& prices, const std::string& wanted, int low, int high) {
    if (low > high) {
        return -1;
    }
    int n = (low + high) / 2;

    if (prices[n].date == wanted) {
        return n;
    }
    else if (wanted < prices[n].date) {
        return find_date(prices, wanted, low, n - 1);
    }
    else {
        return find_date(prices, wanted, n + 1, high);
    }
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

// Calculate merge
// PRE:  a and b are each sorted (smallest first)
// POST: returns one sorted list with all elements of a and b

std::vector<double> merge(const std::vector<double>& a, const std::vector<double>& b) {
    std::vector<double> result;
    unsigned int i = 0;     // top of pile a
    unsigned int j = 0;     // top of pile b

    while (i < a.size() && j < b.size()) {     // both piles still have cards
        if (a[i] <= b[j]) {               // is the top of a smaller (or equal)?
            result.push_back(a[i]);
            i += 1;                  // pile a moves on
        }
        else {
            result.push_back(b[j]);
            j += 1;                  // pile b moves on
        }
    }

    while (i < a.size()) {       // leftover cards in a
        result.push_back(a[i]);
        ++i;
    }
    while (j < b.size()) {       // leftover cards in b
        result.push_back(b[j]);
        ++j;
    }

    return result;
}

//  merge_sort 
// POST: returns the values sorted from smallest to largest

std::vector<double> merge_sort(const std::vector<double>& values) {
    if (values.size() <= 1){
        return values;
    }

    else {
        unsigned int n = values.size() / 2;
        std::vector<double> left;
        std::vector<double> right;

        for(unsigned int i = 0; i < values.size(); ++i){
            if (i < n){
                left.push_back(values[i]);
            }
            else{
                right.push_back(values[i]); 
            }
        }
        return merge(merge_sort(left), merge_sort(right));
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

    // Print the prices (from whole cents)
    for (unsigned int i = 0; i < prices.size(); ++i) {
        std::cout << prices[i].date << "  ";
        print_money(prices[i].cents);
        std::cout << "\n";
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


    // Find the price on a given date with binary search
    int pos = find_date(prices, "2024-01-05", 0, prices.size() - 1);
    if (pos == -1) {
        std::cout << "2024-01-05: not found\n";
    }
    else {
        std::cout << "2024-01-05: price ";
        print_money(prices[pos].cents);
        std::cout << "\n";
    }


    // Portfolio test
    Portfolio p(100000);
    p.buy("2024-01-05", 18118, 3);
    p.buy("2024-01-08", 18556, 10);     // too expensive: refused, no order written down
    p.sell("2024-01-08", 18556, 3);
    std::cout << "Cash: ";
    print_money(p.get_cash());
    std::cout << "\n";
    std::cout << "Orders:\n";
    p.print_orders();

    // Copy test
    Portfolio q = p;                       // q gets its own copy of p's orders
    q.buy("2024-01-09", 18000, 1);         // only q buys
    std::cout << "p:\n";
    p.print_orders();
    std::cout << "q:\n";
    q.print_orders();

    // Assignment test
    Portfolio r(50000);
    r.buy("2024-01-02", 18564, 1);        // r has its own order first
    r = p;                                 // now r becomes a copy of p
    std::cout << "r:\n";
    r.print_orders();
  

    return 0;
}
