//Falcon-180B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    char name[20];
} Item;

void generateItems(Item items[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        items[i].value = rand() % 100;
        sprintf(items[i].name, "Item %d", i + 1);
    }
}

void printItems(Item items[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", items[i].name, items[i].value);
    }
}

void swap(Item* a, Item* b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Item items[], int low, int high) {
    Item pivot = items[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (items[j].value <= pivot.value) {
            i++;
            swap(&items[i], &items[j]);
        }
    }
    swap(&items[i + 1], &items[high]);
    return i + 1;
}

void quickSort(Item items[], int low, int high) {
    if (low < high) {
        int pi = partition(items, low, high);

        quickSort(items, low, pi - 1);
        quickSort(items, pi + 1, high);
    }
}

int main() {
    Item items[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    generateItems(items, size);
    printf("Before sorting:\n");
    printItems(items, size);
    quickSort(items, 0, size - 1);
    printf("After sorting:\n");
    printItems(items, size);
    return 0;
}