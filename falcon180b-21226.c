//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 10000

int primes[MAX_PRIMES];
int num_primes = 0;

void generate_primes() {
    int i, j;
    for (i = 2; i <= MAX_NUM; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
            if (num_primes == MAX_PRIMES) {
                break;
            }
        }
    }
}

int is_prime(int n) {
    int i;
    if (n <= 1) {
        return 0;
    }
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(0));
    generate_primes();

    int num;
    printf("Enter a number: ");
    scanf("%d", &num);

    int count = 0;
    int j;
    for (j = 0; j < num_primes && count < num; j++) {
        if (num % primes[j] == 0) {
            printf("%d ", primes[j]);
            count++;
        }
    }

    return 0;
}