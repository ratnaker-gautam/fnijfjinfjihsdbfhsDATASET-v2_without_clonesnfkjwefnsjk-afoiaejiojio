//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TAM 100000

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int c_search(int *arr, int size, int target) {
    int start = 0, end = size - 1;
    int mid;

    while (start <= end) {
        mid = start + (end - start) / 2;

        if (arr[mid] == target) {
            return mid;
        }

        if (arr[mid] < target) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }

    return -1;
}

int main() {
    int *arr, i, target;

    srand(time(NULL));

    arr = (int *)calloc(TAM, sizeof(int));

    if (!arr) {
        printf("Error: Memory allocation failed!\n");
        return 1;
    }

    printf("Filling the array with random numbers:\n");

    for (i = 0; i < TAM; i++) {
        arr[i] = rand() % 200;
    }

    printf("Array filled:\n");
    print_array(arr, TAM);

    printf("Enter the number to search: ");
    scanf("%d", &target);

    int index = c_search(arr, TAM, target);

    if (index != -1) {
        printf("Number found at position: %d\n", index + 1);
    } else {
        printf("Number not found!\n");
    }

    free(arr);

    return 0;
}