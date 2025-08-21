//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n-1);
    }
}

// Function to calculate the value of pi using the Gregory-Leibniz series
double pi(int n) {
    double p = 0;
    for (int i = 1; i <= n; i++) {
        p += (double)i / (2 * i);
    }
    return p;
}

// Function to calculate the value of e using the series
double e(int n) {
    double e = 1;
    for (int i = 1; i <= n; i++) {
        e *= (double)i / (i * (i + 1));
    }
    return e;
}

int main() {
    int n, m;
    double x, y, z;

    // Calculate the factorial of 5
    n = 5;
    printf("The factorial of %d is %d\n", n, factorial(n));

    // Calculate the value of pi to 5 decimal places
    n = 5;
    y = pi(n);
    printf("The value of pi to 5 decimal places is %f\n", y);

    // Calculate the value of e to 5 decimal places
    n = 5;
    z = e(n);
    printf("The value of e to 5 decimal places is %f\n", z);

    // Calculate the value of sin(x) where x = 2π/5
    x = 2 * M_PI / 5;
    y = sin(x);
    printf("The value of sin(2π/5) is %f\n", y);

    // Calculate the value of cos(x) where x = 2π/5
    x = 2 * M_PI / 5;
    y = cos(x);
    printf("The value of cos(2π/5) is %f\n", y);

    // Calculate the value of tan(x) where x = 2π/5
    x = 2 * M_PI / 5;
    y = tan(x);
    printf("The value of tan(2π/5) is %f\n", y);

    return 0;
}