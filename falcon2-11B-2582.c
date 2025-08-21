//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shape shifting
#include <stdio.h>

void sort(int arr[], int n) {
    int i, j, k, temp, left_size, right_size, max_size;

    max_size = 0;
    for (i = 0; i < n; i++) {
        if (max_size < arr[i])
            max_size = arr[i];
    }

    for (i = 0; i < max_size; i++) {
        left_size = right_size = 0;
        for (j = 0; j < n; j++) {
            if (arr[j] == i)
                left_size++;
            else if (arr[j] > i)
                right_size++;
        }

        if (left_size == right_size) {
            continue;
        } else if (left_size > right_size) {
            for (j = 0; j < n; j++) {
                if (arr[j] == i)
                    continue;
                else if (arr[j] > i) {
                    arr[j] = arr[j] + left_size;
                    break;
                }
            }
        } else {
            for (j = 0; j < n; j++) {
                if (arr[j] == i)
                    continue;
                else if (arr[j] < i) {
                    arr[j] = arr[j] + right_size;
                    break;
                }
            }
        }
    }
}

void print_spiral(int arr[], int n) {
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            printf("%d ", arr[j]);
        }
        for (j = n - 1; j >= i; j--) {
            printf("%d ", arr[j]);
        }
        printf("\n");
    }
}

int main() {
    int arr[] = {1, 4, 3, 7, 2, 8, 9, 5, 6, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    sort(arr, n);
    print_spiral(arr, n);

    return 0;
}