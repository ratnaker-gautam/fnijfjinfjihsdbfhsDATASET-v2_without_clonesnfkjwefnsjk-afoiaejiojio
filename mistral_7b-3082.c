//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000
#define NUM_TESTS 5

typedef struct {
    int num;
    char name[32];
} Person;

void merge(Person arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Person L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].num <= R[j].num) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(Person arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void printArray(Person arr[], int size) {
    printf("Name\tNumber\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%d\n", arr[i].name, arr[i].num);
    }
}

int main() {
    srand(time(NULL));

    Person array[MAX_SIZE];

    printf("Before sorting:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        sprintf(array[i].name, "Person %d", i + 1);
        array[i].num = rand() % 1000;
    }

    mergeSort(array, 0, MAX_SIZE - 1);

    printf("\nAfter sorting:\n");
    printArray(array, MAX_SIZE);

    for (int test = 0; test < NUM_TESTS; test++) {
        int gap = rand() % 500 + 1;

        Person testArray[MAX_SIZE];

        printf("\nTest %d:\n", test + 1);
        printf("Before sorting:\n");
        for (int i = 0; i < MAX_SIZE; i += gap) {
            sprintf(testArray[i / gap].name, "Test %d", i / gap + 1);
            testArray[i / gap].num = rand() % 1000;
        }

        mergeSort(testArray, 0, MAX_SIZE / gap - 1);

        printf("After sorting:\n");
        printArray(testArray, MAX_SIZE / gap);
    }

    return 0;
}