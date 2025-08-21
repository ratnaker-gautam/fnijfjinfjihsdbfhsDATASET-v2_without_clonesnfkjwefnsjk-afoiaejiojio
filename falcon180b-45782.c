//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000

int is_prime(int num);
void generate_primes(int numbers[], int count);

int main() {
    int numbers[MAX_NUMBERS];
    int count = 0;

    srand(time(NULL));

    for (int i = 2; count < MAX_NUMBERS; i++) {
        if (is_prime(i)) {
            numbers[count++] = i;
        }
    }

    printf("Generated %d prime numbers:\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    return 0;
}

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_primes(int numbers[], int count) {
    int num = rand() % 1000000;

    while (!is_prime(num)) {
        num = rand() % 1000000;
    }

    numbers[count] = num;
    count++;
}