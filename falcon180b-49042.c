//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: funny
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_NUM 1000000
#define MAX_FACTOR 1000

bool is_prime(int num, int factor) {
    if (num < 2) {
        return false;
    }
    if (num == 2) {
        return true;
    }
    if (num % 2 == 0) {
        return false;
    }
    for (int i = 3; i <= sqrt(num); i += 2) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    setlocale(LC_ALL, "en_US.UTF-8");
    srand(time(NULL));
    int num = rand() % MAX_NUM + 2;
    printf("Generating prime numbers up to %d...\n", num);
    FILE *fp = fopen("primes.txt", "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    fprintf(fp, "Prime numbers up to %d:\n", num);
    int count = 0;
    for (int i = 2; i <= num; i++) {
        if (is_prime(i, MAX_FACTOR)) {
            fprintf(fp, "%d ", i);
            count++;
        }
        if (count == 50) {
            fprintf(fp, "\n");
            count = 0;
        }
    }
    if (count > 0) {
        fprintf(fp, "\n");
    }
    fclose(fp);
    printf("Done. Check primes.txt for the result.\n");
    return 0;
}