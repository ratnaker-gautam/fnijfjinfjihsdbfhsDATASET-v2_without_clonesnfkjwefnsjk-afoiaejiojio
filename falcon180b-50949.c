//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    char name[20];
} Person;

void swap(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    const Person* personA = (const Person*)a;
    const Person* personB = (const Person*)b;

    if (personA->data > personB->data) {
        return 1;
    } else if (personA->data < personB->data) {
        return -1;
    } else {
        return 0;
    }
}

void printArray(Person arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].data, arr[i].name);
    }
}

int main() {
    srand(time(NULL));

    Person arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    for (int i = 0; i < size; i++) {
        arr[i].data = rand() % 100;
        sprintf(arr[i].name, "Person %d", i + 1);
    }

    qsort(arr, size, sizeof(Person), compare);

    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}