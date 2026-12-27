// Pointer practice
// A pointer stores the address (house number) of another variable.
//   int* p = &x;   p points to x       (&x = "the address of x")
//   *p             what is inside the house p points to

#include <iostream>

// Exercise 4: swap two numbers with pointers
//   a function swap_values(int* a, int* b) that swaps the two values
//   (it gets two addresses, so it can change the variables in main)
//   step 1: remember what is in house a     (int temp = *a;)
//   step 2: put what is in house b into house a
//   step 3: put temp into house b

void swap_values(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {

    // Exercise 1: point at a variable
    //   make an int x with the value 5
    //   make a pointer p that points to x
    //   print x and *p
    //   expected:
    //     x = 5
    //     *p = 5

    int x = 5;
    int *p = &x;

    std::cout << "x = " << x << "\n";
    std::cout << "*p = " << *p << "\n";


    // Exercise 2: change a variable through the pointer
    //   put 7 into x WITHOUT writing x = 7 (use *p)
    //   print x
    //   expected:
    //     x = 7

    *p = 7;

    std::cout << "x = " << x << "\n";


    // Exercise 3: point somewhere else
    //   make an int y with the value 10
    //   let p point to y (p = &y; no star)
    //   add 1 to what p points to (*p = *p + 1;)
    //   print x and y
    //   expected:
    //     x = 7, y = 11

    int y = 10;
    p = &y;
    *p = *p + 1;

    std::cout << "x = " << x << "\n";
    std::cout << "y = " << y << "\n"; 

    // Exercise 5: look at the house number
    //   make an int z with the value 42
    //   make a pointer q that points to z
    //   print these four lines:
    //     "z = "  then z
    //     "&z = " then &z
    //     "q = "  then q
    //     "*q = " then *q
    //   expected (the house number will look different on your computer):
    //     z = 42
    //     &z = 0x7ffd5e8c
    //     q = 0x7ffd5e8c
    //     *q = 42

    int z = 42;
    int* q = &z;

    std::cout << "z = " << z << "\n";
    std::cout << "&z = " << &z << "\n";
    std::cout << "q = " << q << "\n";
    std::cout << "*q = " << *q << "\n";

    return 0;
}