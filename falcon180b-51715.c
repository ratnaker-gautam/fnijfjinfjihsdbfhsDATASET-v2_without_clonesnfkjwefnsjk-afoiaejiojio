//Falcon-180B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int id;
} Data;

void swap(Data* a, Data* b) {
    Data temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    Data* dataA = (Data*)a;
    Data* dataB = (Data*)b;

    if(dataA->data > dataB->data)
        return 1;
    else if(dataA->data < dataB->data)
        return -1;
    else
        return 0;
}

void printArray(Data arr[], int size) {
    int i;
    for(i=0; i<size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int size = rand() % MAX_SIZE + 1;
    Data arr[size];

    int i;
    for(i=0; i<size; i++) {
        arr[i].data = rand() % 100;
        arr[i].id = i;
    }

    qsort(arr, size, sizeof(Data), compare);

    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}