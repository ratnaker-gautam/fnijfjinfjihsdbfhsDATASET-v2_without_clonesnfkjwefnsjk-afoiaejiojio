//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM 10000000

int is_prime(int num) {
    if (num <= 1) {
        return false;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int start_num = 2;
    int count = 0;
    int primes[MAX_NUM];
    primes[0] = 2;
    count++;

    for (int i = 3; count < MAX_NUM; i += 2) {
        if (is_prime(i)) {
            primes[count] = i;
            count++;
        }
    }

    int num_primes = count;
    int num_to_generate = 10;
    int* prime_indices = malloc(num_to_generate * sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < num_to_generate; i++) {
        int rand_num = rand() % num_primes;
        prime_indices[i] = rand_num;
    }

    printf("Generating %d prime numbers:\n", num_to_generate);
    for (int i = 0; i < num_to_generate; i++) {
        printf("%d ", primes[prime_indices[i]]);
    }
    printf("\n");

    free(prime_indices);
    return 0;
}