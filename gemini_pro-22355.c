//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: Alan Turing
#include <stdio.h>

int main(void) {
    // Define some variables
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;

    // Perform some arithmetic operations
    int sum = a + b + c + d;
    int difference = a - b - c - d;
    int product = a * b * c * d;
    int quotient = a / b / c / d;
    int remainder = a % b % c % d;

    // Print the results
    printf("The sum is %d\n", sum);
    printf("The difference is %d\n", difference);
    printf("The product is %d\n", product);
    printf("The quotient is %d\n", quotient);
    printf("The remainder is %d\n", remainder);

    // Perform some bitwise operations
    int and = a & b & c & d;
    int or = a | b | c | d;
    int xor = a ^ b ^ c ^ d;
    int not = ~a;

    // Print the results
    printf("The bitwise AND is %d\n", and);
    printf("The bitwise OR is %d\n", or);
    printf("The bitwise XOR is %d\n", xor);
    printf("The bitwise NOT is %d\n", not);

    // Perform some logical operations
    int equal = (a == b);
    int notEqual = (a != b);
    int greaterThan = (a > b);
    int lessThan = (a < b);
    int greaterThanOrEqual = (a >= b);
    int lessThanOrEqual = (a <= b);

    // Print the results
    printf("The logical equal is %d\n", equal);
    printf("The logical not equal is %d\n", notEqual);
    printf("The logical greater than is %d\n", greaterThan);
    printf("The logical less than is %d\n", lessThan);
    printf("The logical greater than or equal is %d\n", greaterThanOrEqual);
    printf("The logical less than or equal is %d\n", lessThanOrEqual);

    return 0;
}