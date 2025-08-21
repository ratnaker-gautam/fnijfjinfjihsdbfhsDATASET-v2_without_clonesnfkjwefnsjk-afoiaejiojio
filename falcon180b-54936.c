//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

int main() {
    int i, j, k, n, m, a[MAX], b[MAX], c[MAX];
    int sum = 0;
    int prod = 1;
    int gcd = 0;
    int lcm = 0;
    int xor_result = 0;
    int and_result = 0;
    int or_result = 0;
    int left_shift_result = 0;
    int right_shift_result = 0;

    srand(time(NULL));

    for (i = 0; i < MAX; i++) {
        a[i] = rand() % 10;
        b[i] = rand() % 10;
    }

    for (i = 0; i < MAX; i++) {
        sum += a[i] + b[i];
    }

    printf("Sum of elements in arrays a and b: %d\n", sum);

    for (i = 0; i < MAX; i++) {
        prod *= a[i] * b[i];
    }

    printf("Product of elements in arrays a and b: %d\n", prod);

    for (i = 0; i < MAX; i++) {
        if (a[i] > 0 && b[i] > 0) {
            gcd = a[i] > b[i]? b[i] : a[i];
        } else if (a[i] < 0 && b[i] < 0) {
            gcd = -1 * (a[i] > b[i]? b[i] : a[i]);
        }
    }

    printf("GCD of elements in arrays a and b: %d\n", gcd);

    for (i = 0; i < MAX; i++) {
        lcm = (a[i] * b[i]) / gcd;
    }

    printf("LCM of elements in arrays a and b: %d\n", lcm);

    for (i = 0; i < MAX; i++) {
        xor_result ^= a[i] ^ b[i];
    }

    printf("XOR of elements in arrays a and b: %d\n", xor_result);

    for (i = 0; i < MAX; i++) {
        and_result &= a[i] & b[i];
    }

    printf("AND of elements in arrays a and b: %d\n", and_result);

    for (i = 0; i < MAX; i++) {
        or_result |= a[i] | b[i];
    }

    printf("OR of elements in arrays a and b: %d\n", or_result);

    for (i = 0; i < MAX; i++) {
        left_shift_result <<= 1;
        left_shift_result |= a[i] << 1;
    }

    printf("Left shift of elements in array a by 1: %d\n", left_shift_result);

    for (i = 0; i < MAX; i++) {
        right_shift_result >>= 1;
        right_shift_result |= a[i] >> 1;
    }

    printf("Right shift of elements in array a by 1: %d\n", right_shift_result);

    return 0;
}