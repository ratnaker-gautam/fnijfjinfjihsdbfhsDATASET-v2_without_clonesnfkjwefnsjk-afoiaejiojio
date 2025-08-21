//Falcon-180B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define MAX_STRING_SIZE 50

typedef struct {
    char name[MAX_STRING_SIZE];
    int age;
} Person;

void swap(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    const Person* personA = (const Person*)a;
    const Person* personB = (const Person*)b;

    if (personA->age < personB->age) {
        return -1;
    } else if (personA->age > personB->age) {
        return 1;
    } else {
        return 0;
    }
}

void printArray(Person arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }
}

int main() {
    srand(time(NULL));

    Person arr[SIZE];

    for (int i = 0; i < SIZE; i++) {
        arr[i].age = rand() % 100;
        sprintf(arr[i].name, "Person %d", i);
    }

    printf("Unsorted array:\n");
    printArray(arr, SIZE);

    qsort(arr, SIZE, sizeof(Person), compare);

    printf("\nSorted by age:\n");
    printArray(arr, SIZE);

    return 0;
}