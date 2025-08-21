//Falcon-180B DATASET v1.0 Category: Error handling ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

// Custom error handling function
void my_error(int line, char* file, char* func, char* message) {
    fprintf(stderr, "Error: %s\n", message);
    fprintf(stderr, "File: %s\n", file);
    fprintf(stderr, "Function: %s\n", func);
    fprintf(stderr, "Line: %d\n", line);
    exit(1);
}

// Check if a number is positive
bool is_positive(double num) {
    return num > 0;
}

// Calculate the square root of a number
double sqrt_num(double num) {
    if (isnan(num)) {
        my_error(__LINE__, __FILE__, __func__, "Invalid input: NaN");
    }
    if (num < 0) {
        my_error(__LINE__, __FILE__, __func__, "Invalid input: Negative number");
    }
    return sqrt(num);
}

// Calculate the factorial of a number
int factorial(int n) {
    if (n < 0) {
        my_error(__LINE__, __FILE__, __func__, "Invalid input: Negative number");
    }
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    // Example usage of error handling functions
    double num1 = sqrt_num(25);
    double num2 = sqrt_num(-1);
    int fact1 = factorial(5);
    int fact2 = factorial(-3);

    printf("Square root of 25: %lf\n", num1);
    printf("Square root of -1: "); // This will trigger an error
    printf("Factorial of 5: %d\n", fact1);
    printf("Factorial of -3: "); // This will trigger an error

    return 0;
}