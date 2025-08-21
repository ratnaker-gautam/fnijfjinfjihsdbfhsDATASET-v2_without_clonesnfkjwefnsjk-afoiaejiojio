//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: imaginative
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define MAX 1001
#define PRINT_INTERVAL 10

typedef struct {
    int num;
    bool isPrime;
} Number;

void sieveOfEratosthenes(Number arr[]) {
    memset(arr, 0, sizeof(Number) * MAX);

    arr[0].num = 0;
    arr[0].isPrime = false;
    arr[1].num = 1;
    arr[1].isPrime = false;

    for (int i = 2; i < MAX; i++) {
        if (arr[i].isPrime) {
            for (int j = i * i; j < MAX; j += i) {
                arr[j].isPrime = false;
            }
        }
    }
}

void printPrimes(Number arr[]) {
    printf("\nPrime Numbers between 1 and 1000:\n");
    for (int i = 0; i < MAX; i++) {
        if (arr[i].isPrime && arr[i].num <= 1000) {
            printf("%d ", arr[i].num);
            if ((i + 1) % PRINT_INTERVAL == 0) {
                printf("\n");
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Number primeNumbers[MAX];
    sieveOfEratosthenes(primeNumbers);

    printPrimes(primeNumbers);

    int randomNumber;
    int guess;

    do {
        randomNumber = 1 + rand() % 1000;
        printf("\nGuess the prime number between 1 and 1000: ");
        scanf("%d", &guess);
    } while (guess != randomNumber || guess < 1 || guess > 1000);

    printf("\nCongratulations! You have guessed the number %d correctly.\n", randomNumber);

    return 0;
}