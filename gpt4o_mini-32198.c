//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int *primes;
    int size;
    int capacity;
} PrimeList;

// Function declarations
PrimeList* createPrimeList(int capacity);
void destroyPrimeList(PrimeList *list);
void addPrime(PrimeList *list, int prime);
bool isPrime(int number);
void generatePrimesUpTo(PrimeList *list, int limit);
void printPrimeList(PrimeList *list);
void displayBanner(const char *message, int length);

int main() {
    int limit;

    displayBanner("Welcome to the Prime Number Generator", 42);

    printf("Please enter the upper limit for prime number generation: ");
    scanf("%d", &limit);

    if (limit < 2) {
        printf("There are no prime numbers below 2.\n");
        return 0;
    }

    PrimeList *primeList = createPrimeList(limit / log(limit) * 2); // Initial capacity estimate

    generatePrimesUpTo(primeList, limit);
    printPrimeList(primeList);

    destroyPrimeList(primeList);
    return 0;
}

void displayBanner(const char *message, int length) {
    printf("\n");
    for (int i = 0; i < length; i++) {
        printf("=");
    }
    printf("\n%s\n", message);
    for (int i = 0; i < length; i++) {
        printf("=");
    }
    printf("\n\n");
}

PrimeList* createPrimeList(int capacity) {
    PrimeList *list = (PrimeList *) malloc(sizeof(PrimeList));
    list->primes = (int *) malloc(sizeof(int) * capacity);
    list->size = 0;
    list->capacity = capacity;
    return list;
}

void destroyPrimeList(PrimeList *list) {
    free(list->primes);
    free(list);
}

void addPrime(PrimeList *list, int prime) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->primes = (int *) realloc(list->primes, sizeof(int) * list->capacity);
    }
    list->primes[list->size++] = prime;
}

bool isPrime(int number) {
    if (number <= 1) return false;
    if (number <= 3) return true;
    if (number % 2 == 0 || number % 3 == 0) return false;
    
    for (int i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0)
            return false;
    }
    return true;
}

void generatePrimesUpTo(PrimeList *list, int limit) {
    for (int i = 2; i <= limit; i++) {
        if (isPrime(i)) {
            addPrime(list, i);
        }
    }
}

void printPrimeList(PrimeList *list) {
    printf("\nGenerated Prime Numbers:\n");
    for (int i = 0; i < list->size; i++) {
        if (i > 0 && i % 10 == 0) {
            printf("\n"); // New line for every 10 primes for better readability
        }
        printf("%d ", list->primes[i]);
    }
    printf("\n\nTotal primes found: %d\n", list->size);
}