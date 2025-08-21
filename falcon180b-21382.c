//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 1000

int primes[MAX_PRIMES];
int num_primes = 0;

int is_prime(int n) {
    if (n < 2) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void generate_primes() {
    srand(time(0));
    int i = 2;
    while (num_primes < MAX_PRIMES) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
        i++;
    }
}

int main() {
    generate_primes();
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    int j = 0;
    while (j < num_primes) {
        if (primes[j] == num) {
            printf("%d is a prime number.\n", num);
            break;
        }
        j++;
    }
    if (j == num_primes) {
        printf("%d is not a prime number.\n", num);
    }
    return 0;
}