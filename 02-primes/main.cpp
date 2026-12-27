// =====================================================================
// Primes and number theory
// =====================================================================
// Small number-theory functions, from my first semester at ETH Zurich.
//
// Done:
//   is_prime(n)   true if n is a prime number
//   divisor(n)    all divisors of n, e.g. 12 -> 1 2 3 4 6 12
//   gcd(a, b)     greatest common divisor, using the two lists of divisors
//
// Planned:
//   gcd with Euclid's algorithm (faster, and a recursive version)
//   primes_up_to(n)  Sieve of Eratosthenes
//   factorise(n)     prime factorisation, e.g. 60 -> 2 2 3 5
//
// Build and run (from this folder):
//   g++ main.cpp -o main && ./main
// =====================================================================

#include <iostream>
#include <vector>

// POST: returns true if number is a prime (only divisible by 1 and itself), otherwise false
bool is_prime(int number) {
    int i = 2;
    while (i < number && number % i != 0) {
        i += 1;
    }
    if (i == number) {
        return true;
    }
    else {
        return false;
    }
}

// PRE:  n > 0
// POST: returns all divisors of n in increasing order
std::vector<int> divisor(int n) {
    std::vector<int> basket;
    for (int i = 1; i <= n; ++i) {
        if (n % i == 0) {
            basket.push_back(i);
        }
    }
    return basket;
}

// PRE:  a > 0, b > 0
// POST: returns the greatest common divisor of a and b
//       (the largest number that is in both lists of divisors)
int gcd(int a, int b) {
    std::vector<int> list_a = divisor(a);
    std::vector<int> list_b = divisor(b);
    std::vector<int> common;

    for (unsigned int i = 0; i < list_a.size(); i++) {
        for (unsigned int j = 0; j < list_b.size(); j++) {
            if (list_a[i] == list_b[j]) {
                common.push_back(list_a[i]);
            }
        }
    }

    return common[common.size() - 1];   // the lists are sorted, so the last common divisor is the largest
}

int main() {
    std::cout << "is_prime:\n";
    std::cout << "0: " << is_prime(0) << "\n";
    std::cout << "1: " << is_prime(1) << "\n";
    std::cout << "2: " << is_prime(2) << "\n";
    std::cout << "7: " << is_prime(7) << "\n";
    std::cout << "12: " << is_prime(12) << "\n";
    std::cout << "97: " << is_prime(97) << "\n";

    std::cout << "\ndivisors of 12: ";
    std::vector<int> test = divisor(12);
    for (unsigned int i = 0; i < test.size(); i++) {
        std::cout << test[i] << " ";
    }
    std::cout << "\n";

    std::cout << "\ngcd:\n";
    std::cout << "gcd(12, 18) = " << gcd(12, 18) << "\n";
    std::cout << "gcd(48, 18) = " << gcd(48, 18) << "\n";
    std::cout << "gcd(17, 5) = " << gcd(17, 5) << "\n";

    return 0;
}
