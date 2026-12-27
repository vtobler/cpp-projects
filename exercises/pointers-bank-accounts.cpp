// Pointer practice 2: bank accounts
//   &x   = "the address of x"        (normal variable  -> house number)
//   *p   = "what is inside house p"  (house number     -> value)
//   int* = "this variable is a pointer"

#include <iostream>

// Part 3: a function that adds money to an account
//   it gets the ADDRESS of an account, so it can change the real account
void deposit(int* account, int amount) {
    *account = *account + amount;       // fill in: & or * or nothing
}

int main() {
    int anna = 100;     // Anna's account: 100
    int ben = 50;       // Ben's account: 50

    // Part 1: the pointer chooses Anna's account
    int* chosen = &anna;                  // chosen should store Anna's house number
    *chosen = *chosen + 20;             // add 20 to the account chosen points to
    std::cout << "anna = " << anna << ", ben = " << ben << "\n";
    // expected: anna = 120, ben = 50

    // Part 2: the pointer switches to Ben's account
    chosen = &ben;                        // turn the arrow to Ben's house
    *chosen = *chosen - 10;             // take 10 from the account chosen points to
    std::cout << "anna = " << anna << ", ben = " << ben << "\n";
    // expected: anna = 120, ben = 40

    // Part 3: use the function
    deposit(&anna, 5);                    // the function needs Anna's house number
    deposit(&ben, 1000);                  // and Ben's house number
    std::cout << "anna = " << anna << ", ben = " << ben << "\n";
    // expected: anna = 125, ben = 1040

    // Part 4: a second pointer to the same house
    int* other = chosen;                    // other gets the same house number as chosen
    *other = 0;                           // empty the account other points to
    std::cout << "anna = " << anna << ", ben = " << ben << "\n";
    // expected: which account becomes 0? Think about it before you run it!

    return 0;
}