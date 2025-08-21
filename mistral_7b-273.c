//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 10000

typedef struct {
    int key;
    char str[50];
} Element;

void bucketSort(Element arr[], int size) {
    int i, j, bucket, index;
    Element temp;
    int *bucketArray = (int *)calloc(MAX_SIZE / 10, sizeof(int));

    for (i = 0; i < size; i++) {
        bucket = floor((arr[i].key % (MAX_SIZE / 10)) * 10 / (arr[i].key % 10));
        bucketArray[bucket]++;
    }

    for (i = 0; i < MAX_SIZE / 10; i++) {
        index = 0;
        for (j = 0; j < bucketArray[i]; j++) {
            temp = arr[index++];
            arr[index - j] = temp;
        }
        memset(bucketArray + i, 0, sizeof(int));
    }

    free(bucketArray);
}

void printArray(Element arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d: %s\n", arr[i].key, arr[i].str);
    }
}

int main() {
    srand(time(NULL));
    Element arr[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].key = rand() % 100;
        sprintf(arr[i].str, "%c%c%c%c%c", 'A' + rand() % 26, 'A' + rand() % 26, 'A' + rand() % 26, 'A' + rand() % 26, 'A' + rand() % 26);
    }

    clock_t start = clock();
    bucketSort(arr, MAX_SIZE);
    clock_t end = clock();

    printf("Sorted Array:\n");
    printArray(arr, MAX_SIZE);

    printf("\nTime taken: %.6f seconds\n", (end - start) / CLOCKS_PER_SEC);

    return 0;
}