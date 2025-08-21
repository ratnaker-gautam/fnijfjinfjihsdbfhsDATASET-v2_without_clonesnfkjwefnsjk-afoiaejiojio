//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: surprised
#include <stdio.h>

int main() {
    // Surprise! I'm going to show you some bitwise operations!

    // Let's start with the basics:
    int a = 5;  // 0101 in binary
    int b = 10; // 1010 in binary

    // Bitwise AND (&)
    printf("a & b = %d (0100 in binary)\n", a & b); // 4

    // Bitwise OR (|)
    printf("a | b = %d (1111 in binary)\n", a | b); // 15

    // Bitwise XOR (^)
    printf("a ^ b = %d (1011 in binary)\n", a ^ b); // 11

    // Bitwise NOT (~)
    printf("~a = %d (-6 in binary)\n", ~a); // -6

    // Bitwise left shift (<<)
    printf("a << 2 = %d (20 in binary)\n", a << 2); // 20

    // Bitwise right shift (>>)
    printf("a >> 1 = %d (2 in binary)\n", a >> 1); // 2

    // Now, let's get a little more creative:

    // Swap two numbers without using a temporary variable
    a = 5;
    b = 10;
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("a = %d, b = %d\n", a, b); // a = 10, b = 5

    // Check if a number is even or odd
    if (a & 1) {
        printf("a is odd\n");
    } else {
        printf("a is even\n");
    } // a is even

    // Count the number of set bits in a number
    int c = 15; // 1111 in binary
    int count = 0;
    while (c) {
        count += c & 1;
        c >>= 1;
    }
    printf("The number of set bits in c is %d\n", count); // 4

    // Reverse the bits of a number
    c = 15; // 1111 in binary
    int reversed = 0;
    while (c) {
        reversed <<= 1;
        reversed |= c & 1;
        c >>= 1;
    }
    printf("The reversed bits of c is %d\n", reversed); // 7

    // I hope you enjoyed this little surprise!
    return 0;
}