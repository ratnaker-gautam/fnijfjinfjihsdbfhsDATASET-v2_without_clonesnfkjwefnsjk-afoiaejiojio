//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int i, j, k;
    long double ld, sum, product;
    char str[50];

    // Challenge 1: Find the sum of the first 100 prime numbers
    for (i = 2; i <= 100; i++) {
        ld = i * M_PI;
        sum = 0;
        for (j = 2; j <= i; j++) {
            if (i % j == 0) {
                sum += j;
                break;
            }
        }
        if (sum == i) {
            printf("Prime number: %ld\n", i);
            sum = 0;
        }
    }

    // Challenge 2: Find the product of the first 100 prime numbers
    for (i = 2; i <= 100; i++) {
        ld = i * M_PI;
        product = 1;
        for (j = 2; j <= i; j++) {
            if (i % j == 0) {
                product *= j;
                break;
            }
        }
        if (product == i) {
            printf("Prime number: %ld\n", i);
            product = 1;
        }
    }

    // Challenge 3: Find the number of prime numbers less than or equal to 100
    for (i = 2; i <= 100; i++) {
        ld = i * M_PI;
        sum = 0;
        for (j = 2; j <= i; j++) {
            if (i % j == 0) {
                break;
            }
            sum++;
        }
        if (sum == 0) {
            printf("Prime number: %ld\n", i);
        }
    }

    // Challenge 4: Find the number of prime numbers greater than 100
    for (i = 101; i <= 200; i++) {
        ld = i * M_PI;
        sum = 0;
        for (j = 2; j <= i; j++) {
            if (i % j == 0) {
                break;
            }
            sum++;
        }
        if (sum == 0) {
            printf("Prime number: %ld\n", i);
        }
    }

    // Challenge 5: Find the largest prime number less than or equal to 100
    for (i = 2; i <= 100; i++) {
        ld = i * M_PI;
        sum = 0;
        for (j = 2; j <= i; j++) {
            if (i % j == 0) {
                break;
            }
            sum++;
        }
        if (sum == 0) {
            printf("Prime number: %ld\n", i);
            break;
        }
    }

    return 0;
}