//Falcon-180B DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 1000

struct node {
    int data;
    int index;
};

int partition(struct node arr[], int low, int high, int axis) {
    struct node pivot = arr[high];
    arr[high] = arr[low];
    arr[low] = pivot;

    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].data < arr[high].data) {
            i++;
            struct node temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    struct node temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quicksort(struct node arr[], int low, int high, int axis) {
    if (low < high) {
        int pivot_index = partition(arr, low, high, axis);
        quicksort(arr, low, pivot_index - 1, axis);
        quicksort(arr, pivot_index + 1, high, axis);
    }
}

void sort(struct node arr[], int n) {
    int i;
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        arr[i].data = rand() % MAX;
        arr[i].index = i;
    }
    quicksort(arr, 0, n - 1, 0);
}

void print_array(struct node arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    struct node arr[MAX];
    int n = MAX;
    sort(arr, n);
    printf("Sorted array:\n");
    print_array(arr, n);
    return 0;
}