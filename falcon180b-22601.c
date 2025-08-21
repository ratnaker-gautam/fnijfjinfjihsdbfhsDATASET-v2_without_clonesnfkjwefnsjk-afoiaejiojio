//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000
#define M 1000

void init_array(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void selection_sort(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        int min_index = i;
        for(int j = i + 1; j < size; j++) {
            if(arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min_index];
        arr[min_index] = temp;
    }
}

int main() {
    int arr[N];
    init_array(arr, N);
    double start_time, end_time;

    start_time = clock();
    for(int i = 0; i < M; i++) {
        selection_sort(arr, N);
    }
    end_time = clock();

    printf("Time taken: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);
    print_array(arr, N);

    return 0;
}