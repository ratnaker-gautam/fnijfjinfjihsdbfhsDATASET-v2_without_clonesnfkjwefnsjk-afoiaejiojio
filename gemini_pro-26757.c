//GEMINI-pro DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>

int main() {
    // Declare variables
    int a = 10, b = 20, c;

    // Perform addition
    c = a + b;

    // Perform subtraction
    c = a - b;

    // Perform multiplication
    c = a * b;

    // Perform division
    c = a / b;

    // Perform modulus
    c = a % b;

    // Perform increment
    c++;

    // Perform decrement
    c--;

    // Perform logical AND
    c = a && b;

    // Perform logical OR
    c = a || b;

    // Perform logical NOT
    c = !a;

    // Perform bitwise AND
    c = a & b;

    // Perform bitwise OR
    c = a | b;

    // Perform bitwise XOR
    c = a ^ b;

    // Perform bitwise NOT
    c = ~a;

    // Perform left shift
    c = a << 2;

    // Perform right shift
    c = a >> 2;

    // Perform assignment
    c = a;

    // Perform addition and assignment
    c += a;

    // Perform subtraction and assignment
    c -= a;

    // Perform multiplication and assignment
    c *= a;

    // Perform division and assignment
    c /= a;

    // Perform modulus and assignment
    c %= a;

    // Perform bitwise AND and assignment
    c &= a;

    // Perform bitwise OR and assignment
    c |= a;

    // Perform bitwise XOR and assignment
    c ^= a;

    // Perform left shift and assignment
    c <<= 2;

    // Perform right shift and assignment
    c >>= 2;

    // Perform conditional operator
    c = (a > b) ? a : b;

    // Perform switch case
    switch (c) {
        case 1:
            printf("One\n");
            break;
        case 2:
            printf("Two\n");
            break;
        default:
            printf("Default\n");
            break;
    }

    // Perform while loop
    while (c > 0) {
        printf("While loop\n");
        c--;
    }

    // Perform do-while loop
    do {
        printf("Do-while loop\n");
        c++;
    } while (c < 10);

    // Perform for loop
    for (c = 0; c < 10; c++) {
        printf("For loop\n");
    }

    // Perform goto statement
    goto label;

label:
    printf("Goto statement\n");

    return 0;
}