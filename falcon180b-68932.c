//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_DIGITS 10

typedef struct {
    int number;
    int digits;
} Number;

void generateRandomNumber(Number* number) {
    int digits = rand() % MAX_DIGITS + 1;
    int maxDigit = pow(10, digits - 1);
    number->number = rand() % maxDigit + 1;
    number->digits = digits;
}

void printNumber(Number number) {
    int i;
    for (i = number.digits - 1; i >= 0; i--) {
        printf("%d", (number.number / (int)pow(10, i)) % 10);
    }
}

int compareNumbers(Number* num1, Number* num2) {
    return (num1->number - num2->number);
}

void sortNumbers(Number* numbers, int count) {
    qsort(numbers, count, sizeof(Number), compareNumbers);
}

int main() {
    srand(time(NULL));

    Number numbers[MAX_NUMBERS];
    int count = 0;

    while (count < MAX_NUMBERS) {
        generateRandomNumber(&numbers[count]);
        count++;
    }

    printf("Unsorted numbers:\n");
    for (int i = 0; i < count; i++) {
        printNumber(numbers[i]);
        printf("\n");
    }

    sortNumbers(numbers, count);

    printf("\nSorted numbers:\n");
    for (int i = 0; i < count; i++) {
        printNumber(numbers[i]);
        printf("\n");
    }

    return 0;
}