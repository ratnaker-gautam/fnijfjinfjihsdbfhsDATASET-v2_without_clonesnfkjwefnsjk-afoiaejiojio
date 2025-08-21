//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 10000

int is_prime(int num);
void generate_primes(int nums[], int num_primes);
void print_primes(int nums[], int num_primes);

int main() {
    int nums[MAX_NUM];
    int num_primes = 0;
    int i, j, num;

    srand(time(NULL));

    // Fill array with random numbers
    for (i = 0; i < MAX_NUM; i++) {
        nums[i] = rand() % MAX_NUM;
    }

    // Generate primes
    generate_primes(nums, &num_primes);

    // Print primes
    printf("Prime numbers:\n");
    for (i = 0; i < num_primes; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    return 0;
}

int is_prime(int num) {
    int i;

    if (num <= 1) {
        return 0;
    }

    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_primes(int nums[], int num_primes) {
    int i, j, num;

    for (i = 0; i < MAX_NUM; i++) {
        num = nums[i];
        if (is_prime(num)) {
            if (num_primes >= MAX_PRIMES) {
                break;
            }
            nums[num_primes] = num;
            num_primes++;
        }
    }
}

void print_primes(int nums[], int num_primes) {
    int i;

    for (i = 0; i < num_primes; i++) {
        printf("%d ", nums[i]);
    }
}