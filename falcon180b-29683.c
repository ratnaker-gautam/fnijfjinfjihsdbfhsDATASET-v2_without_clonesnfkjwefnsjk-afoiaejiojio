//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 1000000

int arr[MAX];

void generate_array() {
    int i;
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % MAX;
    }
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    generate_array();
    quick_sort(arr, 0, MAX - 1);
    int sum = 0;
    int max_sum = 0;
    int start = 0;
    int end = 0;
    for (int i = 0; i < MAX; i++) {
        sum += arr[i];
        if (sum > max_sum) {
            max_sum = sum;
            start = end;
            end = i;
        }
        if (sum < 0) {
            sum = 0;
            end = i + 1;
        }
    }
    printf("Maximum sum of contiguous elements: %d\n", max_sum);
    printf("Starting index: %d\n", start);
    printf("Ending index: %d\n", end);
    return 0;
}