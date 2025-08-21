//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Alan Turing
#include <stdio.h>

/* Define the function prototypes */
int is_odd(int);
int is_even(int);
void swap(int*, int*);
int partition(int*, int, int);
void quicksort(int*, int, int);

/* Define the main function */
int main() {
    int arr[] = {3, 2, 1, 5, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    quicksort(arr, 0, n - 1);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}

/* Define the helper functions */
int is_odd(int x) {
    return x % 2 == 1;
}

int is_even(int x) {
    return x % 2 == 0;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (is_odd(arr[j])) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i+1], &arr[high]);

    return (i+1);
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}