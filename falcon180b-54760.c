//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000
#define MAX_VALUE 100

int bucket_sort(int *arr, int n) {
    int i, j, count[MAX_VALUE + 1] = {0};
    int bucket[MAX_VALUE + 1][100];

    for (i = 0; i <= MAX_VALUE; i++) {
        for (j = 0; j < n; j++) {
            if (arr[j] <= i * 10) {
                bucket[i][count[i]++] = arr[j];
            }
        }
    }

    for (i = 0; i <= MAX_VALUE; i++) {
        for (j = 0; j < count[i]; j++) {
            arr[j * SIZE / n + i * 10] = bucket[i][j];
        }
    }

    return 0;
}

void generate_array(int *arr, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX_VALUE;
    }
}

void print_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    int n = SIZE;

    generate_array(arr, n);
    printf("Unsorted Array:\n");
    print_array(arr, n);

    bucket_sort(arr, n);
    printf("Sorted Array:\n");
    print_array(arr, n);

    return 0;
}