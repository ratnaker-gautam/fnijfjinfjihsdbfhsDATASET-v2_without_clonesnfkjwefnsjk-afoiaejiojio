//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: automated
#include <stdio.h>

int main(void) {
    int a = 10, b = 5, c;

    // Basic arithmetic operations
    c = a + b;
    printf("Addition: %d\n", c);

    c = a - b;
    printf("Subtraction: %d\n", c);

    c = a * b;
    printf("Multiplication: %d\n", c);

    c = a / b;
    printf("Division: %d\n", c);

    c = a % b;
    printf("Modulo: %d\n", c);

    // Increment and decrement operators
    c = a++;
    printf("Post-increment: %d\n", c);

    c = ++a;
    printf("Pre-increment: %d\n", c);

    c = a--;
    printf("Post-decrement: %d\n", c);

    c = --a;
    printf("Pre-decrement: %d\n", c);

    // Assignment operators
    c += a;
    printf("Addition assignment: %d\n", c);

    c -= a;
    printf("Subtraction assignment: %d\n", c);

    c *= a;
    printf("Multiplication assignment: %d\n", c);

    c /= a;
    printf("Division assignment: %d\n", c);

    c %= a;
    printf("Modulo assignment: %d\n", c);

    // Relational operators
    if (a == b) {
        printf("Equal to\n");
    } else {
        printf("Not equal to\n");
    }

    if (a != b) {
        printf("Not equal to\n");
    } else {
        printf("Equal to\n");
    }

    if (a > b) {
        printf("Greater than\n");
    } else {
        printf("Not greater than\n");
    }

    if (a < b) {
        printf("Less than\n");
    } else {
        printf("Not less than\n");
    }

    if (a >= b) {
        printf("Greater than or equal to\n");
    } else {
        printf("Not greater than or equal to\n");
    }

    if (a <= b) {
        printf("Less than or equal to\n");
    } else {
        printf("Not less than or equal to\n");
    }

    // Logical operators
    if (a && b) {
        printf("Both a and b are true\n");
    } else {
        printf("Either a or b is false\n");
    }

    if (a || b) {
        printf("Either a or b is true\n");
    } else {
        printf("Both a and b are false\n");
    }

    if (!a) {
        printf("a is false\n");
    } else {
        printf("a is true\n");
    }

    // Bitwise operators
    c = a & b;
    printf("Bitwise AND: %d\n", c);

    c = a | b;
    printf("Bitwise OR: %d\n", c);

    c = a ^ b;
    printf("Bitwise XOR: %d\n", c);

    c = ~a;
    printf("Bitwise NOT: %d\n", c);

    // Left and right shift operators
    c = a << 2;
    printf("Left shift: %d\n", c);

    c = a >> 2;
    printf("Right shift: %d\n", c);

    return 0;
}