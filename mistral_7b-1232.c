//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void generateRandomNumbers(int *numbers, int size);
void printNumbers(int *numbers, int size);
void addNumbers(int *numbers, int size, int *sum, int *average);
void multiplyNumbers(int *numbers, int size, int *product);

int main() {
    int numbers[MAX];
    int sum, average, product;

    printf("Welcome to the Arithmetic Magic Show!\n");

    generateRandomNumbers(numbers, MAX);
    printf("Here are some randomly generated numbers:\n");
    printNumbers(numbers, MAX);

    addNumbers(numbers, MAX, &sum, &average);
    printf("\nThe sum of these numbers is %d\n", sum);
    printf("And the average is %d\n", average);

    multiplyNumbers(numbers, MAX, &product);
    printf("\nThe product of these numbers is %d\n", product);

    return 0;
}

void generateRandomNumbers(int *numbers, int size) {
    int i;
    srand(time(NULL));

    for (i = 0; i < size; i++) {
        numbers[i] = rand() % 100;
    }
}

void printNumbers(int *numbers, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");
}

void addNumbers(int *numbers, int size, int *sum, int *average) {
    int i, currentSum = 0;

    for (i = 0; i < size; i++) {
        currentSum += numbers[i];
    }

    *sum = currentSum;
    *average = currentSum / size;
}

void multiplyNumbers(int *numbers, int size, int *product) {
    int i, currentProduct = 1;

    for (i = 0; i < size; i++) {
        currentProduct *= numbers[i];
    }

    *product = currentProduct;
}