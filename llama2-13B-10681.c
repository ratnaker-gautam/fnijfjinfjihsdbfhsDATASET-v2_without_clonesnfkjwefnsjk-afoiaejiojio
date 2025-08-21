//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define M 1000
#define N 100

int main() {
    int i, j, k, n;
    double a, b, c, d, e, f, g, h, i1, i2, j1, j2, k1, k2;
    char str[M];

    // Initialize variables
    for (i = 0; i < M; i++) {
        str[i] = '0';
    }
    n = N;

    // Part 1: Generate random numbers
    for (i = 0; i < N; i++) {
        a = drand48() * 100.0;
        b = drand48() * 100.0;
        c = drand48() * 100.0;
        d = drand48() * 100.0;
        e = drand48() * 100.0;
        f = drand48() * 100.0;
        g = drand48() * 100.0;
        h = drand48() * 100.0;
        i1 = a + b;
        i2 = c + d;
        j1 = e + f;
        j2 = g + h;
        k1 = i1 + j1;
        k2 = i2 + j2;
        str[i] = (k1 < k2) ? 'L' : 'R';
    }

    // Part 2: Check for palindrome
    for (i = 0; i < N; i++) {
        if (str[i] != str[N - i - 1]) {
            printf("Not a palindrome\n");
            return 0;
        }
    }

    // Part 3: Print the palindrome
    for (i = 0; i < N; i++) {
        printf("%c", str[i]);
    }

    return 0;
}