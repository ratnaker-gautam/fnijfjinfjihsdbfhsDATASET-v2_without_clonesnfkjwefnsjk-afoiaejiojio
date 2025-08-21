//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateRandomNumbers(int arr[SIZE]);
void displayArray(int arr[SIZE]);
void safeBubbleSort(int arr[SIZE]);

int main() {
    int arr[SIZE];

    generateRandomNumbers(arr);
    displayArray(arr);
    safeBubbleSort(arr);
    displayArray(arr);

    return 0;
}

void generateRandomNumbers(int arr[SIZE]) {
    int i;
    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
    }
}

void displayArray(int arr[SIZE]) {
    int i;

    printf("\nArray before sorting:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void safeBubbleSort(int arr[SIZE]) {
    int i, j, temp, flag;

    for (i = 0; i < SIZE - 1; i++) {
        flag = 0;

        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
            }
        }

        if (!flag) {
            break;
        }
    }
}