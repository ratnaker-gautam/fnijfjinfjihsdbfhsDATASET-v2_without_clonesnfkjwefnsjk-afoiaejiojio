//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 10

typedef struct Product {
    char name[50];
    int quantity;
} Product;

typedef struct CircularBuffer {
    Product buffer[BUFFER_SIZE];
    int head;
    int tail;
} CircularBuffer;

void initializeBuffer(CircularBuffer *buffer) {
    buffer->head = 0;
    buffer->tail = 0;
}

bool isFull(CircularBuffer *buffer) {
    int next = (buffer->head + 1) % BUFFER_SIZE;
    return (next == buffer->tail);
}

bool addProduct(CircularBuffer *buffer, const char *name, int quantity) {
    if (isFull(buffer)) {
        printf("Error: Inventory is full.\n");
        return false;
    }

    strcpy(buffer->buffer[buffer->head].name, name);
    buffer->buffer[buffer->head].quantity = quantity;
    buffer->head = (buffer->head + 1) % BUFFER_SIZE;

    return true;
}

bool removeProduct(CircularBuffer *buffer, const char *name) {
    int index = -1;

    for (int i = buffer->head; i != buffer->tail; i = (i + 1) % BUFFER_SIZE) {
        if (strcmp(buffer->buffer[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Product not found in inventory.\n");
        return false;
    }

    buffer->buffer[index].quantity = 0;
    buffer->head = (buffer->head + 1) % BUFFER_SIZE;

    return true;
}

bool checkInventory(const CircularBuffer *buffer, const char *name) {
    for (int i = buffer->head; i != buffer->tail; i = (i + 1) % BUFFER_SIZE) {
        if (strcmp(buffer->buffer[i].name, name) == 0) {
            printf("Product %s: Quantity %d\n", name, buffer->buffer[i].quantity);
            return true;
        }
    }

    printf("Error: Product not found in inventory.\n");
    return false;
}

int main() {
    CircularBuffer inventory;
    initializeBuffer(&inventory);

    addProduct(&inventory, "Apple", 5);
    addProduct(&inventory, "Banana", 3);
    addProduct(&inventory, "Orange", 7);

    checkInventory(&inventory, "Apple");
    checkInventory(&inventory, "Orange");
    checkInventory(&inventory, "Mango");

    removeProduct(&inventory, "Banana");

    checkInventory(&inventory, "Apple");
    checkInventory(&inventory, "Orange");
    checkInventory(&inventory, "Banana"); // Should not find it

    return 0;
}