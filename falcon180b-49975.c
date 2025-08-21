//Falcon-180B DATASET v1.0 Category: Sorting ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

typedef struct {
    int key;
    char name[20];
} Person;

void swap(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    const Person* personA = a;
    const Person* personB = b;

    if (personA->key < personB->key) {
        return -1;
    } else if (personA->key > personB->key) {
        return 1;
    } else {
        return 0;
    }
}

void printArray(Person arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s\n", arr[i].key, arr[i].name);
    }
}

int main() {
    Person arr[SIZE];
    int n = 0;

    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i].key = rand() % 1000;
        sprintf(arr[i].name, "Person %d", i + 1);
        n++;
    }

    qsort(arr, n, sizeof(Person), compare);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}