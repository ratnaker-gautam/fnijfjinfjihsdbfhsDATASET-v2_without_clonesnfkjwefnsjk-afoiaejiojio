//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct ArrayList {
    int size;
    int capacity;
    int* data;
} ArrayList;

ArrayList* createArrayList() {
    ArrayList* list = malloc(sizeof(ArrayList));
    if (list == NULL) {
        printf("Memory error: Could not allocate memory for ArrayList.\n");
        exit(EXIT_FAILURE);
    }

    list->data = malloc(MAX_SIZE * sizeof(int));
    if (list->data == NULL) {
        printf("Memory error: Could not allocate memory for ArrayList data.\n");
        free(list);
        exit(EXIT_FAILURE);
    }

    list->size = 0;
    list->capacity = MAX_SIZE;

    return list;
}

void resizeArrayList(ArrayList* list) {
    int* newData = malloc((list->capacity + MAX_SIZE) * sizeof(int));
    if (newData == NULL) {
        printf("Memory error: Could not allocate memory for new ArrayList data.\n");
        exit(EXIT_FAILURE);
    }

    if (list->size > 0) {
        memcpy(newData, list->data, list->size * sizeof(int));
    }

    free(list->data);
    list->data = newData;
    list->capacity += MAX_SIZE;
}

void addElementArrayList(ArrayList* list, int element) {
    if (list->size >= list->capacity) {
        resizeArrayList(list);
    }

    list->data[list->size] = element;
    list->size++;
}

void removeElementArrayList(ArrayList* list, int index) {
    if (index < 0 || index >= list->size) {
        printf("Error: Index out of bounds.\n");
        return;
    }

    int temp = list->data[index];
    memmove(&list->data[index], &list->data[index + 1], (list->size - index - 1) * sizeof(int));
    list->size--;

    free( &list->data[list->size] );
}

void printArrayList(ArrayList* list) {
    printf("ArrayList size: %d, capacity: %d\n", list->size, list->capacity);
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

int main() {
    ArrayList* list = createArrayList();

    addElementArrayList(list, 1);
    addElementArrayList(list, 2);
    addElementArrayList(list, 3);
    addElementArrayList(list, 4);

    printArrayList(list);

    removeElementArrayList(list, 2);

    printArrayList(list);

    free(list);

    return 0;
}