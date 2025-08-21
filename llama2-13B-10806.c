//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define INF 1000000000
#define EPS 0.0000000001

int main() {
    int i, j, k;
    long long int a, b, c;
    double d, e, f;
    char str[100];

    // Initialize variables
    a = 42;
    b = 24;
    c = 10;
    d = 3.14159;
    e = 2.71828;
    f = 1.61803;

    // Perform some arithmetic operations
    c = (a + b) * (d + e) / f;
    k = (c * f) / (d + e);
    j = k * (a - b) / c;
    i = j * (d - e) / f;

    // Print the results
    printf("a + b = %lld\n", a + b);
    printf("d + e = %f\n", d + e);
    printf("c = %lld\n", c);
    printf("k = %f\n", k);
    printf("j = %f\n", j);
    printf("i = %f\n", i);

    // Check for overflow and underflow
    if (a > INF || b > INF || c > INF || d > INF || e > INF || f > INF) {
        printf("OVERFLOW\n");
    } else if (a < -INF || b < -INF || c < -INF || d < -INF || e < -INF || f < -INF) {
        printf("UNDERFLOW\n");
    }

    // Check for floating-point errors
    if (fabs(d - e) > EPS || fabs(c - f) > EPS) {
        printf("FLOATING-POINT ERROR\n");
    }

    // Check for division by zero
    if (k == 0 || j == 0 || i == 0) {
        printf("DIVISION BY ZERO\n");
    }

    // Print the final results
    printf("Final results:\n");
    printf("a + b = %lld\n", a + b);
    printf("d + e = %f\n", d + e);
    printf("c = %lld\n", c);
    printf("k = %f\n", k);
    printf("j = %f\n", j);
    printf("i = %f\n", i);

    return 0;
}