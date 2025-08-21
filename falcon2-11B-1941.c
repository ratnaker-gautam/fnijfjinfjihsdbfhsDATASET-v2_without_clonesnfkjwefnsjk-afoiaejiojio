//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: immersive
#include<stdio.h>
#include<stdlib.h>
#define MAX_SIZE 100

void bucket_sort(int arr[], int size)
{
    int bucket[MAX_SIZE];
    int i, j, n = size;
    int max_val = 0, min_val = MAX_SIZE;

    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    for (i = 0; i < n; i++) {
        bucket[arr[i]]++;
    }

    for (i = 1; i < MAX_SIZE; i++) {
        bucket[i] += bucket[i - 1];
    }

    for (i = n - 1; i >= 0; i--) {
        if (bucket[arr[i]] == 0) {
            max_val = i;
            break;
        }
        bucket[arr[i]]--;
    }

    for (i = n - 1; i >= max_val; i--) {
        bucket[arr[i]]++;
    }

    for (i = 0; i < n; i++) {
        bucket[arr[i]]--;
    }

    for (i = 0; i < n; i++) {
        arr[i] = max_val;
    }
}

int main()
{
    int arr[10] = {5, 8, 2, 7, 1, 3, 9, 4, 6, 0};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucket_sort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}