//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000

int arr[SIZE];

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int invasive_search(int arr[], int target, int left, int right) {
    if (left > right)
        return -1;

    int mid = left + (right - left) / 2;

    // If target is at mid position
    if (arr[mid] == target)
        return mid;

    // If target is greater, it can only be at right subarray
    if (arr[mid] < target) {
        invasive_search(arr, target, mid + 1, right);
    } else { // If target is smaller, it can only be at left subarray
        invasive_search(arr, target, left, mid - 1);
    }
}

void shuffle(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&arr[i], &arr[j]);
    }
}

int main() {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = i;
    }

    shuffle(arr, SIZE);

    int target = 547;
    int result = invasive_search(arr, target, 0, SIZE - 1);

    if (result == -1)
        printf("Target %d not found in the array.\n", target);
    else
        printf("Target %d found at index %d.\n", target, result);

    return 0;
}