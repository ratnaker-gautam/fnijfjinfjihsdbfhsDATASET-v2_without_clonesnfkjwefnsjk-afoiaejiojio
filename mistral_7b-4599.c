//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int key;
    char name[20];
} Element;

Element arr[10];

void print_arr(Element arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d %s\n", arr[i].key, arr[i].name);
    }
}

int c_search(Element arr[], int size, int key) {
    int low = 0, high = size - 1, mid;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid].key == key) {
            return mid;
        }

        if (arr[mid].key > key) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return -1;
}

int main() {
    int i, j, k, l;
    int keys[] = {2, 7, 11, 15, 18, 22, 29, 31, 37, 41};
    char names[10][20] = {"Tom", "John", "Mike", "Jake", "Steve", "Lucas", "Ben", "Mark", "Rick", "Adam"};

    for (i = 0; i < 10; i++) {
        arr[i].key = keys[i];
        strcpy(arr[i].name, names[i]);
    }

    print_arr(arr, 10);

    printf("\nSearching for key 15: ");
    k = c_search(arr, 10, 15);
    if (k == -1) {
        printf("Key not found.\n");
    } else {
        printf("Key found at index %d.\n", k);
    }

    printf("\nSearching for key 5: ");
    l = c_search(arr, 10, 5);
    if (l == -1) {
        printf("Key not found.\n");
    } else {
        printf("Key found at index %d.\n", l);
    }

    return 0;
}