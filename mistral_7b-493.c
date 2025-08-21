//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100000

typedef struct {
    int key;
    int index;
} Element;

void generateRandomArray(Element arr[]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i].key = rand() % 200 + 1;
        arr[i].index = i;
    }
}

bool binarySearch(Element arr[], int low, int high, int key) {
    if (high >= low) {
        int mid = low + (high - low) / 2;
        if (arr[mid].key == key)
            return true;

        if (arr[mid].key > key)
            high = mid - 1;
        else
            low = mid + 1;
    }

    return false;
}

void printArray(Element arr[]) {
    for (int i = 0; i < SIZE; i++)
        printf("%d ", arr[i].key);
    printf("\n");
}

int main() {
    Element arr[SIZE];
    int key;

    generateRandomArray(arr);
    printArray(arr);

    printf("Enter the number to search: ");
    scanf("%d", &key);

    int low = 0, high = SIZE - 1;
    if (binarySearch(arr, low, high, key))
        printf("Element found at index %d.\n", arr[low].index);
    else
        printf("Element not found.\n");

    return 0;
}

// Magic numbers for testing
#define TEST_KEY 75
#define TEST_RUNS 10

int main_magic() {
    Element arr[SIZE];
    int result, runs = 0;

    for (int i = 0; i < TEST_RUNS; i++) {
        generateRandomArray(arr);
        result = binarySearch(arr, 0, SIZE - 1, TEST_KEY);
        if (!result)
            runs++;
    }

    printf("Search success rate: %.2f%%\n", ((float)(TEST_RUNS - runs) / TEST_RUNS) * 100);

    return 0;
}