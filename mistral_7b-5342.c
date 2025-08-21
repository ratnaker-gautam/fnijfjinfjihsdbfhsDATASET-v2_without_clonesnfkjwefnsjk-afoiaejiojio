//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 1000000

typedef struct {
    int num;
    int isPrime;
} Number;

void sieveOfEratosthenes(Number *numbers) {
    for (int i = 0; i < MAX; i++) {
        numbers[i].num = i;
        numbers[i].isPrime = 1;
    }

    numbers[0].isPrime = 0;
    numbers[1].isPrime = 0;

    for (int p = 2; p * p <= MAX; p++) {
        if (numbers[p].isPrime) {
            for (int i = p * p; i <= MAX; i += p) {
                numbers[i].isPrime = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Number primeNumbers[MAX];
    sieveOfEratosthenes(primeNumbers);

    printf("Prime numbers from 0 to %d:\n", MAX);
    for (int i = 0; i < MAX; i++) {
        if (primeNumbers[i].isPrime) {
            printf("%d ", primeNumbers[i].num);
        }
    }
    printf("\n");

    int targetNumber = rand() % 10000 + 1;
    printf("Target number: %d\n", targetNumber);

    int found = 0;
    for (int i = 0; i < MAX && !found; i++) {
        if (primeNumbers[i].isPrime && primeNumbers[i].num > targetNumber) {
            found = 1;
            printf("Closest prime number to %d: %d\n", targetNumber, primeNumbers[i].num);
        }
    }

    if (!found) {
        printf("No prime number found closer to %d than %d\n", targetNumber, primeNumbers[MAX - 1].num);
    }

    return 0;
}