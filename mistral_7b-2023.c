//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 50

typedef struct {
    int index;
    char value[MAX_SIZE];
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Element arr[], int low, int high) {
    int pivot = arr[high].index;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (strcmp(arr[j].value, arr[pivot].value) < 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Element arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void readInput(Element arr[], int *n) {
    char input[MAX_SIZE];
    int i = 0, j = 0;

    printf("Enter the number of elements: ");
    scanf("%d", n);

    if (*n <= 0 || *n > MAX_SIZE) {
        printf("Invalid input. The number of elements should be greater than 0 and less than %d.\n", MAX_SIZE);
        exit(EXIT_FAILURE);
    }

    printf("Enter the elements:\n");

    for (; i < *n; i++) {
        fgets(input, MAX_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';

        strcpy(arr[i].value, input);
        arr[i].index = i;
    }
}

void printArray(Element arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s  %d\n", arr[i].value, arr[i].index);
    }
}

int main() {
    Element arr[MAX_SIZE];
    int n;

    readInput(arr, &n);
    quickSort(arr, 0, n - 1);
    printArray(arr, n);

    return 0;
}