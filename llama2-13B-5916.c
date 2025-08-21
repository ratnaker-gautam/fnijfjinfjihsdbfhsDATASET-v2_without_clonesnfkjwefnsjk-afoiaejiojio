//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MIN_VALUE -1000
#define MAX_VALUE 1000

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void printString(char str[]) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        printf("%c ", str[i]);
    }
    printf("\n");
}

void printRandomNumbers(int minValue, int maxValue, int count) {
    int i;
    for (i = 0; i < count; i++) {
        int randomNumber = minValue + (rand() % (maxValue - minValue + 1));
        printf("%d ", randomNumber);
    }
    printf("\n");
}

void printFibonacci(int n) {
    if (n == 0) {
        printf(1);
    } else if (n == 1) {
        printf(1);
    } else {
        int prev = 0, curr = 1;
        for (int i = 2; i <= n; i++) {
            prev = curr;
            curr = prev + curr;
            printf("%d ", curr);
        }
        printf("\n");
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    char str[] = "Hello, World!";

    printArray(arr, size);
    printString(str);

    int minValue = MIN_VALUE, maxValue = MAX_VALUE, count = 10;
    printRandomNumbers(minValue, maxValue, count);

    int n = 5;
    printFibonacci(n);

    return 0;
}