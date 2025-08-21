//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int search(int arr[], int target) {
    int left = 0;
    int right = SIZE - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    int target;

    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array:\n");
    printArray(arr, SIZE);

    printf("Enter target value: ");
    scanf("%d", &target);

    int result = search(arr, target);

    if (result == -1) {
        printf("Target value not found\n");
    } else {
        printf("Target value found at index %d\n", result);
    }

    return 0;
}