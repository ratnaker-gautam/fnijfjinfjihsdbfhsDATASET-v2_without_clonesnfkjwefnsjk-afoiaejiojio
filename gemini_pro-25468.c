//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Define variables
    int a = 10;
    int b = 5;
    float c = 3.14;
    float d = 2.71;

    // Basic arithmetic operations
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d\n", a / b);
    printf("a %% b = %d\n", a % b);

    // Increment and decrement operators
    printf("++a = %d\n", ++a);
    printf("--a = %d\n", --a);

    // Assignment operators
    printf("a += b = %d\n", a += b);
    printf("a -= b = %d\n", a -= b);
    printf("a *= b = %d\n", a *= b);
    printf("a /= b = %d\n", a /= b);
    printf("a %%= b = %d\n", a %= b);

    // Conditional operators
    printf("a > b ? a : b = %d\n", a > b ? a : b);
    printf("a < b ? a : b = %d\n", a < b ? a : b);
    printf("a == b ? a : b = %d\n", a == b ? a : b);
    printf("a != b ? a : b = %d\n", a != b ? a : b);
    printf("a >= b ? a : b = %d\n", a >= b ? a : b);
    printf("a <= b ? a : b = %d\n", a <= b ? a : b);

    // Logical operators
    printf("a && b = %d\n", a && b);
    printf("a || b = %d\n", a || b);
    printf("!a = %d\n", !a);

    // Bitwise operators
    printf("a & b = %d\n", a & b);
    printf("a | b = %d\n", a | b);
    printf("a ^ b = %d\n", a ^ b);
    printf("~a = %d\n", ~a);
    printf("a << b = %d\n", a << b);
    printf("a >> b = %d\n", a >> b);

    // Math library functions
    printf("sin(c) = %f\n", sin(c));
    printf("cos(c) = %f\n", cos(c));
    printf("tan(c) = %f\n", tan(c));
    printf("asin(d) = %f\n", asin(d));
    printf("acos(d) = %f\n", acos(d));
    printf("atan(d) = %f\n", atan(d));
    printf("sqrt(c) = %f\n", sqrt(c));
    printf("pow(c, d) = %f\n", pow(c, d));
    printf("fabs(d) = %f\n", fabs(d));
    printf("ceil(d) = %f\n", ceil(d));
    printf("floor(d) = %f\n", floor(d));
    printf("round(d) = %f\n", round(d));

    return 0;
}