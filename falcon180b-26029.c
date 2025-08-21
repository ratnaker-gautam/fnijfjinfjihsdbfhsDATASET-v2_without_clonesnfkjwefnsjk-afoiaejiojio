//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: rigorous
#include <stdio.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NUM 1000000

// Function to check if a number is prime or not
bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate primes
void generate_primes() {
    int i, j;
    bool primes[MAX_NUM];
    for (i = 2; i <= MAX_NUM; i++) {
        primes[i] = true;
    }
    primes[0] = primes[1] = false;
    for (i = 2; i <= sqrt(MAX_NUM); i++) {
        for (j = i * i; j <= MAX_NUM; j += i) {
            primes[j] = false;
        }
    }
    int count = 0;
    for (i = 2; i <= MAX_NUM; i++) {
        if (primes[i]) {
            printf("%d ", i);
            count++;
        }
        if (count == 10) {
            printf("\n");
            count = 0;
        }
    }
    printf("\n");
}

int main() {
    generate_primes();
    return 0;
}