// Primes & number theory
// Learning project from my first semester at ETH Zurich.
//
// PLAN
// 1. is_prime(n)      -> true if n is a prime, otherwise false
//                        practise: bool return type, loop with early return, % operator
// 2. gcd(a, b)        -> greatest common divisor (Euclid's algorithm)
//                        practise: while loop, %, later a recursive version
// 3. primes_up_to(n)  -> all primes up to n (Sieve of Eratosthenes)
//                        practise: std::vector<bool>, nested loops
// 4. factorise(n)     -> prime factorisation, e.g. 60 -> 2 2 3 5
//                        practise: returning a vector, functions working together

#include <iostream>
#include <vector>
#include <cassert>

// TASK 1: is_prime
// A prime is a natural number greater than 1, only divisible by 1 and itself.
// Examples: is_prime(7) -> true, is_prime(12) -> false, is_prime(1) -> false
// Tools: n % d == 0 means "d divides n"; a return inside a loop ends the function.
// Think: Which divisors do I try? When can I stop early? What about 0 and 1?

// (write is_prime here)

bool is_prime (int number){
    int i=2;
    while (i < number && number % i != 0) {
        i += 1;
    }
    if (i == number){
        return true;
    }
    else {
        return false;
    }

}





// TASK 2: gcd:

std::vector<int> divisor(int n) {
    std::vector<int> basket;
    for(int i = 1; i <= n; ++i){
        if (n%i==0){
            basket.push_back(i);
        }
    }
    return basket;
}

int main() {
    std::cout << "0: " << is_prime(0) << "\n";
    std::cout << "1: " << is_prime(1) << "\n";
    std::cout << "2: " << is_prime(2) << "\n";
    std::cout << "7: " << is_prime(7) << "\n";
    std::cout << "12: " << is_prime(12) << "\n";
    std::cout << "97: " << is_prime(97) << "\n";

    std::vector<int> test = divisor(12);
    for (int i = 0; i < test.size(); i++) {
        std::cout << test[i] << " ";
    }
    std::cout << "\n";

    return 0;
}