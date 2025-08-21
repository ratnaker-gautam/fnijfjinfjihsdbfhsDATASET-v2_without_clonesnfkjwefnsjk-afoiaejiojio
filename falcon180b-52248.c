//Falcon-180B DATASET v1.0 Category: Educational ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void init(int arr[]);
void print(int arr[]);
void swap(int *a, int *b);
void selectionSort(int arr[]);

int main() {
    int arr[SIZE];
    init(arr);
    selectionSort(arr);
    printf("Sorted array: ");
    print(arr);
    return 0;
}

void init(int arr[]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

void print(int arr[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSort(int arr[]) {
    int minIndex;
    for (int i = 0; i < SIZE - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < SIZE; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[i], &arr[minIndex]);
    }
}