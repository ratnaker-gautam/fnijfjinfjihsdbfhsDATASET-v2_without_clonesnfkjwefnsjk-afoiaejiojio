//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EPS 0.000001

int main() {
    float a, b, c, d, e, f;
    int t, n;

    // Generate a random number for a and b
    a = (float)rand() / RAND_MAX;
    b = (float)rand() / RAND_MAX;

    // Calculate c and d
    c = a * b;
    d = a + b;

    // Calculate e and f
    e = c * d;
    f = c / d;

    // Check for overflow and underflow
    if (e > 1000000000.0f) {
        printf("Overflow detected! e = %f\n", e);
    } else if (e < -1000000000.0f) {
        printf("Underflow detected! e = %f\n", e);
    }

    if (f > 1000000000.0f) {
        printf("Overflow detected! f = %f\n", f);
    } else if (f < -1000000000.0f) {
        printf("Underflow detected! f = %f\n", f);
    }

    // Calculate the result of a^n and (a+b)^n
    n = 10;
    for (t = 0; t < n; t++) {
        a = a * a;
        b = b * b;
        c = a + b;
        d = c * c;
        e = d * a;
        f = e + b;
    }

    // Print the results
    printf("a^10 = %f\n", a);
    printf("(a+b)^10 = %f\n", c);

    return 0;
}