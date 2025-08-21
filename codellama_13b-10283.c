//Code Llama-13B DATASET v1.0 Category: Arithmetic ; Style: future-proof
/*
 * A future-proof arithmetic example program in C.
 *
 * This program demonstrates the use of the "auto" keyword, which
 * allows the compiler to automatically deduce the type of a variable.
 * It also demonstrates the use of the "const" keyword, which
 * specifies that a variable is a constant and cannot be modified.
 *
 * This program also demonstrates the use of the "return" keyword,
 * which is used to return a value from a function.
 *
 * Finally, this program demonstrates the use of the "enum" keyword,
 * which is used to define an enumerated type.
 */

#include <stdio.h>

int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
int divide(int a, int b);

enum ArithmeticOperation {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE
};

int main() {
    int a = 5;
    int b = 3;
    int result = 0;

    result = add(a, b);
    printf("5 + 3 = %d\n", result);

    result = subtract(a, b);
    printf("5 - 3 = %d\n", result);

    result = multiply(a, b);
    printf("5 * 3 = %d\n", result);

    result = divide(a, b);
    printf("5 / 3 = %d\n", result);

    return 0;
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}