//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

// Function to generate a random integer between 0 and n-1
int rand_int(int n) {
    return rand() % n;
}

// Function to generate a random permutation of an array
void rand_perm(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand_int(n);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Function to sort an array using quicksort
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // Recursion
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

// Function to measure the execution time of a function
double elapsed_time(clock_t start_time, clock_t end_time) {
    double elapsed_seconds = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    return elapsed_seconds;
}

int main() {
    int arr[MAX_SIZE];
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    clock_t start_time = clock();
    quicksort(arr, 0, MAX_SIZE - 1);
    clock_t end_time = clock();

    double elapsed_time_1 = elapsed_time(start_time, end_time);
    printf("Quicksort time: %lf seconds\n", elapsed_time_1);

    return 0;
}