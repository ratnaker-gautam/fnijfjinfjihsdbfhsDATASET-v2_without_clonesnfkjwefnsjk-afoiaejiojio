//Falcon-180B DATASET v1.0 Category: Sorting ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    char name[30];
} person_t;

void swap(person_t* a, person_t* b) {
    person_t temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    person_t* personA = (person_t*)a;
    person_t* personB = (person_t*)b;

    if (personA->data < personB->data) {
        return -1;
    } else if (personA->data > personB->data) {
        return 1;
    } else {
        return 0;
    }
}

void print_array(person_t arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d %s\n", arr[i].data, arr[i].name);
    }
}

int main() {
    srand(time(NULL));

    person_t arr[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int data = rand() % 1000;
        char name[30];
        sprintf(name, "Person %d", data);

        person_t newPerson = {data, name};
        arr[size++] = newPerson;
    }

    qsort(arr, size, sizeof(person_t), compare);

    printf("Sorted array:\n");
    print_array(arr, size);

    return 0;
}