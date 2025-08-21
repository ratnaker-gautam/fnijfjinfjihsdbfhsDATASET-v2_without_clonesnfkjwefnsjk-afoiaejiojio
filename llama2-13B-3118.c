//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define M 1000000
#define N 1000

int main() {
    int i, j, k;
    long long int a, b, c, d, e, f, g;
    char str[N];

    // Initialize variables
    for (i = 0; i < N; i++) {
        str[i] = '0';
    }
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    e = 0;
    f = 0;
    g = 0;

    // Generate random numbers
    for (i = 0; i < M; i++) {
        a = (rand() % 10) + 1;
        b = (rand() % 10) + 1;
        c = (rand() % 10) + 1;
        d = (rand() % 10) + 1;
        e = (rand() % 10) + 1;
        f = (rand() % 10) + 1;
        g = (rand() % 10) + 1;

        // Perform arithmetic operations
        for (j = 0; j < N; j++) {
            if (str[j] == '+') {
                a += c;
                b += d;
                c += e;
                d += f;
                e += g;
                f = 0;
                g = 0;
            } else if (str[j] == '-') {
                a -= c;
                b -= d;
                c -= e;
                d -= f;
                e -= g;
                f = 0;
                g = 0;
            } else if (str[j] == '*') {
                a *= c;
                b *= d;
                c *= e;
                d *= f;
                e *= g;
                f = 0;
                g = 0;
            } else if (str[j] == '/') {
                if (c == 0) {
                    printf("Error: division by zero\n");
                    return 1;
                }
                a /= c;
                b /= d;
                c /= e;
                d /= f;
                e /= g;
                f = 0;
                g = 0;
            } else if (str[j] == '^') {
                a = pow(a, c);
                b = pow(b, d);
                c = pow(c, e);
                d = pow(d, f);
                e = pow(e, g);
                f = 0;
                g = 0;
            }
        }

        // Print results
        for (j = 0; j < N; j++) {
            printf("%c%lld", str[j], a);
        }
        printf("\n");

        // Reset variables
        for (j = 0; j < N; j++) {
            str[j] = '0';
        }
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        e = 0;
        f = 0;
        g = 0;
    }

    return 0;
}