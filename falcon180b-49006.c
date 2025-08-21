//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: secure
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 1000
#define MAX_TRIES 10

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int num_primes = 0;
    int primes[MAX_PRIMES];
    int tries = 0;
    int num;
    printf("Generating %d prime numbers:\n", MAX_PRIMES);
    while (num_primes < MAX_PRIMES) {
        num = rand() % MAX_NUM + 2;
        if (is_prime(num)) {
            if (num_primes >= MAX_PRIMES) {
                printf("Tried %d times, but could not generate more than %d primes.\n", tries, MAX_PRIMES);
                break;
            }
            primes[num_primes] = num;
            num_primes++;
        } else {
            tries++;
            if (tries >= MAX_TRIES) {
                printf("Tried %d times, but could not generate more than %d primes.\n", tries, MAX_PRIMES);
                break;
            }
        }
    }
    printf("Prime numbers generated:\n");
    for (int i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
    return 0;
}