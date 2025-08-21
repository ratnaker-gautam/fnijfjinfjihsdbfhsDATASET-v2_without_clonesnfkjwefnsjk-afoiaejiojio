//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

#define MAX_SIZE 100000

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int arr[MAX_SIZE] = {0};
    int n = sizeof(arr) / sizeof(arr[0]);
    srand(time(NULL));

    clock_t start, end;
    double cpu_time;

    for (int i = 0; i < 100; i++) {
        start = clock();
        bubble_sort(arr, n);
        end = clock();
        cpu_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Bubble Sort: %d iterations, %.2f seconds\n", n, cpu_time);

        start = clock();
        insertion_sort(arr, n);
        end = clock();
        cpu_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Insertion Sort: %d iterations, %.2f seconds\n", n, cpu_time);
    }

    return 0;
}