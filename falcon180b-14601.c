//Falcon-180B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 1000

typedef struct {
    int data;
    char name[50];
} record;

void swap(record* a, record* b) {
    record temp = *a;
    *a = *b;
    *b = temp;
}

int compare_name(const void* a, const void* b) {
    return strcmp(((record*)a)->name, ((record*)b)->name);
}

int compare_data(const void* a, const void* b) {
    return ((record*)a)->data - ((record*)b)->data;
}

void print_array(record arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].data, arr[i].name);
    }
}

int main() {
    record arr[SIZE];
    srand(time(0));

    for (int i = 0; i < SIZE; i++) {
        arr[i].data = rand() % 1000;
        sprintf(arr[i].name, "Name %d", i);
    }

    qsort(arr, SIZE, sizeof(record), compare_name);
    printf("Sorted by name:\n");
    print_array(arr, SIZE);

    qsort(arr, SIZE, sizeof(record), compare_data);
    printf("\nSorted by data:\n");
    print_array(arr, SIZE);

    return 0;
}