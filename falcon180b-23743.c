//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} data_t;

void insert(data_t *arr, int size, int data) {
    if (size == MAX_SIZE) {
        printf("Error: Array is full!\n");
        return;
    }

    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data == data) {
            printf("Error: Element already exists!\n");
            return;
        }
    }

    arr[size].data = data;
    arr[size].index = size;
    size++;
}

void delete(data_t *arr, int size, int data) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data == data) {
            int j;
            for (j = i; j < size - 1; j++) {
                arr[j] = arr[j + 1];
            }
            size--;
            return;
        }
    }

    printf("Error: Element not found!\n");
}

void search(data_t *arr, int size, int data) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data == data) {
            printf("Element found at index %d\n", arr[i].index);
            return;
        }
    }

    printf("Element not found!\n");
}

void display(data_t *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    data_t arr[MAX_SIZE];
    int size = 0;

    insert(arr, size, 10);
    insert(arr, size, 20);
    insert(arr, size, 30);
    insert(arr, size, 40);
    insert(arr, size, 50);

    display(arr, size);

    search(arr, size, 30);
    search(arr, size, 60);

    delete(arr, size, 20);

    display(arr, size);

    return 0;
}