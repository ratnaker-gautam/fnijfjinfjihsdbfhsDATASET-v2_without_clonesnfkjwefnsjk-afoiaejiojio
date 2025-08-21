//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ELEMENTS 1000
#define WORD_LENGTH 50
#define SEED 1314213

typedef struct {
    int key;
    char name[WORD_LENGTH];
} Element;

void iteraPrint(Element* arr, int index, int size) {
    if (index >= size) return;

    printf("Position %d: Key %d, Name %s\n", index, arr[index].key, arr[index].name);
}

int cSearch(Element* arr, int size, int keyToFind) {
    int startIndex = 0, endIndex = size - 1, midIndex;

    srand(SEED);

    while (startIndex <= endIndex) {
        midIndex = rand() % (endIndex - startIndex + 1) + startIndex;

        if (arr[midIndex].key == keyToFind) {
            iteraPrint(arr, midIndex, size);
            return midIndex;
        }

        if (arr[midIndex].key < keyToFind) {
            startIndex = midIndex + 1;
        } else {
            endIndex = midIndex - 1;
        }
    }

    printf("Element not found.\n");
    return -1;
}

void fillArrayWithRandomNamesAndKeys(Element* arr, int size) {
    int i;

    for (i = 0; i < size; i++) {
        arr[i].key = rand() % 1000;

        int len = rand() % WORD_LENGTH + 1;
        arr[i].name[len] = '\0';

        for (int j = 0; j < len; j++) {
            arr[i].name[j] = rand() % 26 + 'A';
        }
    }
}

int main() {
    clock_t startTime, endTime;
    double timeDifference;

    Element* elements = (Element*)calloc(MAX_ELEMENTS, sizeof(Element));

    if (elements == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    fillArrayWithRandomNamesAndKeys(elements, MAX_ELEMENTS);

    int keyToFind = rand() % 1000;

    startTime = clock();
    cSearch(elements, MAX_ELEMENTS, keyToFind);
    endTime = clock();

    timeDifference = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    free(elements);

    printf("Search completed in %f seconds.\n", timeDifference);

    return 0;
}