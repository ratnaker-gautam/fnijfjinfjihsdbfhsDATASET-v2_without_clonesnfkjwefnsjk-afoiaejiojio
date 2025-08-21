//Falcon-180B DATASET v1.0 Category: Sorting ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int id;
} Element;

Element arr[MAX_SIZE];
int num_elements;

void init() {
    num_elements = 0;
}

void insert(int data, int id) {
    if (num_elements >= MAX_SIZE) {
        printf("Error: Array is full.\n");
        return;
    }

    arr[num_elements].data = data;
    arr[num_elements].id = id;
    num_elements++;
}

void display() {
    printf("Array:\n");
    for (int i = 0; i < num_elements; i++) {
        printf("%d (%d)\n", arr[i].data, arr[i].id);
    }
}

void bubble_sort() {
    int temp;
    for (int i = 0; i < num_elements - 1; i++) {
        for (int j = 0; j < num_elements - i - 1; j++) {
            if (arr[j].data > arr[j + 1].data) {
                temp = arr[j].data;
                arr[j].data = arr[j + 1].data;
                arr[j + 1].data = temp;

                temp = arr[j].id;
                arr[j].id = arr[j + 1].id;
                arr[j + 1].id = temp;
            }
        }
    }
}

int main() {
    init();

    insert(5, 1);
    insert(2, 2);
    insert(8, 3);
    insert(1, 4);

    display();

    bubble_sort();

    display();

    return 0;
}