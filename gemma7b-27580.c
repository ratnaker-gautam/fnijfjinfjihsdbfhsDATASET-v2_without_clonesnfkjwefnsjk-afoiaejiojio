//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORAGE 1024

typedef struct Item {
    char name[256];
    int quantity;
    struct Item* next;
} Item;

typedef struct Storage {
    Item* head;
    Item* tail;
    int size;
    int storage_space;
} Storage;

int main() {
    Storage* storage = malloc(sizeof(Storage));
    storage->head = NULL;
    storage->tail = NULL;
    storage->size = 0;
    storage->storage_space = MAX_STORAGE;

    // Backup items
    Item* item1 = malloc(sizeof(Item));
    strcpy(item1->name, "Sword");
    item1->quantity = 10;
    item1->next = NULL;

    Item* item2 = malloc(sizeof(Item));
    strcpy(item2->name, "Shield");
    item2->quantity = 5;
    item2->next = NULL;

    Item* item3 = malloc(sizeof(Item));
    strcpy(item3->name, "Potion");
    item3->quantity = 20;
    item3->next = NULL;

    addToStorage(storage, item1);
    addToStorage(storage, item2);
    addToStorage(storage, item3);

    // Print items
    printStorage(storage);

    // Free items and storage
    free(item1);
    free(item2);
    free(item3);
    free(storage);

    return 0;
}

void addToStorage(Storage* storage, Item* item) {
    if (storage->size == storage->storage_space) {
        return;
    }

    if (storage->head == NULL) {
        storage->head = item;
        storage->tail = item;
    } else {
        storage->tail->next = item;
        storage->tail = item;
    }

    storage->size++;
}

void printStorage(Storage* storage) {
    Item* item = storage->head;

    while (item) {
        printf("%s: %d\n", item->name, item->quantity);
        item = item->next;
    }
}