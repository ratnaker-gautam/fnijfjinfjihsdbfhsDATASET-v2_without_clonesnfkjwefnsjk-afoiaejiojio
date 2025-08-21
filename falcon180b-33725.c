//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000000 // maximum number to check for primality
#define TRUE 1
#define FALSE 0

int is_prime(int n) {
    if (n <= 1) {
        return FALSE;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

void generate_primes(int start, int end) {
    printf("Generating prime numbers from %d to %d...\n", start, end);
    system("clear");
    int count = 0;
    for (int i = start; i <= end; i++) {
        if (is_prime(i)) {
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
    srand(time(NULL));
    int start = rand() % MAX + 1;
    int end = rand() % MAX + 1;
    if (start > end) {
        int temp = start;
        start = end;
        end = temp;
    }
    printf("Generating prime numbers from %d to %d...\n", start, end);
    generate_primes(start, end);
    return 0;
}