//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define SORT_DEBUG 1

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    int i, j, temp;

    if (low < high) {
        int mid = (low + high) / 2;

        if (SORT_DEBUG) {
            printf("Sorting: low = %d, high = %d, mid = %d\n", low, high, mid);
        }

        sort(arr, low, mid);
        sort(arr, mid + 1, high);

        i = low;
        j = mid + 1;

        while (i <= mid && j <= high) {
            if (arr[i] <= arr[j]) {
                swap(arr[i], arr[j]);
                i++;
            } else {
                swap(arr[i], arr[j]);
                j++;
            }
        }

        if (i <= mid) {
            sort(arr, i, mid);
        }

        if (j <= high) {
            sort(arr, j, high);
        }
    }
}

int main() {
    int arr[MAX_LENGTH];
    int i, j, n;

    printf("Enter %d integers: ", MAX_LENGTH);

    for (i = 0; i < MAX_LENGTH; i++) {
        arr[i] = 0;
    }

    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        arr[i] = i + 1;
    }

    if (SORT_DEBUG) {
        printf("Before sort: ");
        for (i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }

    sort(arr, 0, n - 1);

    if (SORT_DEBUG) {
        printf("After sort: ");
        for (i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }

    return 0;
}