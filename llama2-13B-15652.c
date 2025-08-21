//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Surprise! We're going to use a custom comparison function!
int compare(const void *a, const void *b) {
    int num1 = *(int *)a;
    int num2 = *(int *)b;
    if (num1 > num2) {
        return 1;
    } else if (num1 < num2) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    int arr[5] = {4, 2, 6, 1, 3};
    int i, j, k;

    // Surprise! We're going to shuffle the array first!
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Surprise! We're going to use a randomized quicksort!
    for (i = 0; i < 5; i++) {
        int pivot = arr[i];
        int left = i + 1;
        int right = 4;

        while (left < right) {
            while (compare(arr + left, pivot) < 0) {
                left++;
            }
            while (compare(arr + right, pivot) > 0) {
                right--;
            }

            if (left < right) {
                swap(arr + left, arr + right);
            }
        }
    }

    // Surprise! We're going to print the sorted array in reverse!
    for (i = 4; i >= 0; i--) {
        printf("%d ", arr[i]);
    }

    return 0;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}