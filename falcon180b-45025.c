//Falcon-180B DATASET v1.0 Category: Educational ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_NUM 10

int main() {
    srand(time(NULL));
    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int searchNum = rand() % MAX_NUM;
    int searchResult = binarySearch(arr, size, searchNum);

    if (searchResult == -1) {
        printf("Element not found in the array.\n");
    } else {
        printf("Element found at index %d.\n", searchResult);
    }

    return 0;
}

int binarySearch(int arr[], int size, int searchNum) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == searchNum) {
            return mid;
        } else if (arr[mid] < searchNum) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}