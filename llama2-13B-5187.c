//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <math.h>

// Function to calculate the factorial of a given integer
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the value of PI using the Gregory-Leibniz series
double pi(int n) {
    double result = 0;
    for (int i = 1; i <= n; i++) {
        result += (double)i / (2 * (double)i + 1);
    }
    return result;
}

// Function to calculate the value of Euler's totient function for a given integer
int totient(int n) {
    int result = 0;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            result += (int)((double)i / (double)n);
        }
    }
    return result;
}

int main() {
    int n, k;
    double result;

    // Calculate the factorial of 5 using recursive function
    n = 5;
    k = factorial(n);
    printf("The factorial of 5 is: %d\n", k);

    // Calculate the value of PI using the Gregory-Leibniz series for n = 20
    n = 20;
    result = pi(n);
    printf("The value of PI for n = 20 is: %f\n", result);

    // Calculate the value of Euler's totient function for n = 30
    n = 30;
    result = totient(n);
    printf("The value of Euler's totient function for n = 30 is: %d\n", result);

    return 0;
}