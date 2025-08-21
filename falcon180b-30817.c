//Falcon-180B DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} Element;

void swap(Element* a, Element* b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Element arr[], int low, int high) {
    Element pivot = arr[(low + high) / 2];
    Element temp = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].data < pivot.data) {
            swap(&arr[i + 1], &arr[j]);
            i++;
        }
    }

    swap(&arr[i + 1], &temp);

    return i + 1;
}

void quickSort(Element arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    Element arr[MAX_SIZE];
    int n;

    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }

    printf("Enter the number of elements to sort: ");
    scanf("%d", &n);

    quickSort(arr, 0, n - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i].data);
    }

    return 0;
}