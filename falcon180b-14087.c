//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NUM 10000000
#define MAX_PRIMES 1000

int primes[MAX_NUM];
int num_primes = 0;

void init_primes() {
    for (int i = 2; i < MAX_NUM; i++) {
        primes[i] = true;
    }
    primes[0] = false;
    primes[1] = false;
}

int is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    int sqrt_n = sqrt(n);
    for (int i = 2; i <= sqrt_n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    init_primes();
    int start_num = 0;
    printf("Enter the starting number: ");
    scanf("%d", &start_num);
    int end_num = start_num + MAX_NUM - 1;
    if (end_num > MAX_NUM) {
        end_num = MAX_NUM;
    }
    printf("Generating prime numbers between %d and %d...\n", start_num, end_num);
    srand(time(NULL));
    for (int i = start_num; i <= end_num; i++) {
        if (is_prime(i)) {
            primes[i] = false;
            num_primes++;
            if (num_primes >= MAX_PRIMES) {
                break;
            }
        }
    }
    printf("Found %d prime numbers:\n", num_primes);
    for (int i = 2; i < MAX_NUM; i++) {
        if (primes[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
    return 0;
}