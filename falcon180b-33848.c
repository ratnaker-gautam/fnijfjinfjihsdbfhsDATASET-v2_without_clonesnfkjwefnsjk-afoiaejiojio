//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_NUM 1000000

int isPrime(int n) {
    int i, j;

    if (n <= 1) {
        return 0;
    }

    for (i = 2; i <= sqrt(n); i++) {
        for (j = 2; j <= sqrt(n); j++) {
            if (i == j) {
                break;
            }

            if (n % i == 0) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    int i, count = 0;
    FILE *fp;

    fp = fopen("primes.txt", "w");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    for (i = 2; count < MAX_NUM; i++) {
        if (isPrime(i)) {
            fprintf(fp, "%d\n", i);
            count++;
        }
    }

    fclose(fp);
    printf("Generated %d prime numbers.\n", count);

    return 0;
}