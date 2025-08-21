//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: retro
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Declare our retro variables
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

    // Let's play a game of FizzBuzz!
    for (i = 1; i <= 100; i++) {
        j = i % 3;
        k = i % 5;

        // Print "Fizz", "Buzz", or "FizzBuzz" depending on the value of i
        if (j == 0 && k == 0) {
            printf("FizzBuzz\n");
        } else if (j == 0) {
            printf("Fizz\n");
        } else if (k == 0) {
            printf("Buzz\n");
        } else {
            printf("%d\n", i);
        }
    }

    // Now let's get a little more advanced
    l = 0;
    m = 1;

    // Calculate the Fibonacci sequence
    for (i = 0; i < 20; i++) {
        n = l + m;
        l = m;
        m = n;

        // Print the Fibonacci number
        printf("%d\n", n);
    }

    // Time for some prime number fun
    o = 2;

    // Find all prime numbers up to 100
    while (o <= 100) {
        p = 2;
        q = 0;

        // Check if o is prime
        while (p <= o / 2) {
            if (o % p == 0) {
                q = 1;
                break;
            }
            p++;
        }

        // Print the prime number
        if (q == 0) {
            printf("%d\n", o);
        }

        // Move on to the next number
        o++;
    }

    // And finally, let's calculate the factorial of a number
    r = 1;
    s = 5;

    // Calculate the factorial
    for (i = 1; i <= s; i++) {
        r *= i;
    }

    // Print the factorial
    printf("%d\n", r);

    return 0;
}