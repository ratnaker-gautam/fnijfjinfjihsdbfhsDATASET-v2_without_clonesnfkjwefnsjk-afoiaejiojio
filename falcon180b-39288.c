//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int index;
} Element;

void insert(Element arr[], int size, int newElement) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data > newElement) {
            arr[i].index++;
            arr[i].data--;
        }
    }
    arr[size].data = newElement;
    arr[size].index = size;
    size++;
}

void delete(Element arr[], int size, int deleteElement) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data == deleteElement) {
            if (arr[i].index == size - 1) {
                arr[i].index--;
                arr[i].data++;
            } else {
                arr[i] = arr[size - 1];
                arr[size - 1].index = i;
                size--;
            }
            break;
        }
    }
}

void search(Element arr[], int size, int searchElement) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].data == searchElement) {
            printf("Element found at index %d\n", arr[i].index);
            break;
        }
    }
}

int main() {
    Element arr[MAX_SIZE];
    int size = 0;

    insert(arr, size, 10);
    insert(arr, size, 20);
    insert(arr, size, 30);
    insert(arr, size, 40);
    insert(arr, size, 50);

    search(arr, size, 30);

    delete(arr, size, 20);

    search(arr, size, 20);

    return 0;
}