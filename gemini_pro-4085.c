//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: imaginative
#include <stdio.h>
#include <time.h>

// Timing Function
long long get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

// Merge Sort
void merge(int* arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int left_arr[n1], right_arr[n2];
    for (int i = 0; i < n1; i++) left_arr[i] = arr[left + i];
    for (int i = 0; i < n2; i++) right_arr[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (left_arr[i] <= right_arr[j]) arr[k++] = left_arr[i++];
        else arr[k++] = right_arr[j++];
    }

    while (i < n1) arr[k++] = left_arr[i++];
    while (j < n2) arr[k++] = right_arr[j++];
}

void merge_sort(int* arr, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Quick Sort
int partition(int* arr, int left, int right) {
    int pivot = arr[right];
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[right];
    arr[right] = temp;

    return i + 1;
}

void quick_sort(int* arr, int left, int right) {
    if (left < right) {
        int pivot = partition(arr, left, right);
        quick_sort(arr, left, pivot - 1);
        quick_sort(arr, pivot + 1, right);
    }
}

// Fibonacci Sequence
int fibonacci(int n) {
    if (n <= 1) return n;
    else return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    // Array of Size 10000
    int arr[10000];

    // Generate Random Array
    for (int i = 0; i < 10000; i++) arr[i] = rand() % 10000;

    // Measure Merge Sort Time
    long long start_time = get_time();
    merge_sort(arr, 0, 9999);
    long long end_time = get_time();
    long long merge_sort_time = end_time - start_time;

    // Measure Quick Sort Time
    start_time = get_time();
    quick_sort(arr, 0, 9999);
    end_time = get_time();
    long long quick_sort_time = end_time - start_time;

    // Measure Fibonacci Time
    start_time = get_time();
    fibonacci(45);
    end_time = get_time();
    long long fibonacci_time = end_time - start_time;

    // Print Results
    printf("Merge Sort Time: %lld ns\n", merge_sort_time);
    printf("Quick Sort Time: %lld ns\n", quick_sort_time);
    printf("Fibonacci Time (45): %lld ns\n", fibonacci_time);

    return 0;
}