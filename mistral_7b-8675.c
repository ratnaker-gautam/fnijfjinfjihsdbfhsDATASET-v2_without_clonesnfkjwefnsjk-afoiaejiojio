//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 1000001

typedef struct {
    int key;
    int index;
} Element;

void pigeonholeSearch(int arr[], int size, int p) {
    Element table[TABLE_SIZE];

    for (int i = 0; i < size; i++) {
        int hash = (arr[i] % TABLE_SIZE + p) % TABLE_SIZE;
        if (table[hash].key == -1) {
            table[hash].key = arr[i];
            table[hash].index = i;
        } else if (arr[i] < table[hash].key) {
            for (int j = hash + 1; j < TABLE_SIZE; j++) {
                if (table[j].key == -1) {
                    table[j].key = arr[i];
                    table[j].index = i;
                    break;
                } else if (arr[i] < table[j].key) {
                    int temp = table[j].key;
                    int tempIndex = table[j].index;
                    table[j].key = arr[i];
                    table[j].index = i;
                    arr[i] = temp;
                    break;
                }
            }
        }
    }

    printf("Element found at index: %d\n", table[0].index);
}

int main() {
    int arr[] = {34, 23, 12, 54, 67, 12, 89, 34, 78, 33, 11, 56, 22, 33, 55};
    int size = sizeof(arr) / sizeof(arr[0]);
    int p = 101;

    srand(time(NULL));
    pigeonholeSearch(arr, size, p);

    return 0;
}