//Falcon-180B DATASET v1.0 Category: Educational ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void init(int arr[]);
void print(int arr[]);
void swap(int *a, int *b);
void bubble_sort(int arr[], int n);

int main() {
    int arr[SIZE];
    int i, choice, random;

    srand(time(0));

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted array:\n");
    print(arr);

    do {
        printf("\n");
        printf("1. Bubble Sort\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            bubble_sort(arr, SIZE);
            printf("\nSorted array:\n");
            print(arr);
            break;

        case 2:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 2);

    return 0;
}

void init(int arr[]) {
    int i;

    for (i = 0; i < SIZE; i++) {
        arr[i] = 0;
    }
}

void print(int arr[]) {
    int i;

    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
}

void swap(int *a, int *b) {
    int temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int n) {
    int i, j, temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}