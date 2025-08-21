//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} ItemList;

void initializeList(ItemList *list) {
    list->size = 0;
}

void addItem(ItemList *list, int id, const char *name) {
    if (list->size < MAX_SIZE) {
        list->items[list->size].id = id;
        strncpy(list->items[list->size].name, name, NAME_LENGTH);
        list->items[list->size].name[NAME_LENGTH - 1] = '\0';
        list->size++;
    } else {
        printf("Item list is full. Cannot add more items.\n");
    }
}

int linearSearch(const ItemList *list, int id) {
    for (int i = 0; i < list->size; i++) {
        if (list->items[i].id == id) {
            return i; // Index of the found item
        }
    }
    return -1; // Not found
}

int binarySearch(const ItemList *list, int id) {
    int left = 0;
    int right = list->size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (list->items[mid].id == id) {
            return mid; // Index of the found item
        }
        if (list->items[mid].id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1; // Not found
}

void sortItems(ItemList *list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->items[j].id > list->items[j + 1].id) {
                Item temp = list->items[j];
                list->items[j] = list->items[j + 1];
                list->items[j + 1] = temp;
            }
        }
    }
}

void displayItems(const ItemList *list) {
    printf("Item List:\n");
    for (int i = 0; i < list->size; i++) {
        printf("ID: %d, Name: %s\n", list->items[i].id, list->items[i].name);
    }
}

int main() {
    ItemList itemList;
    initializeList(&itemList);

    addItem(&itemList, 3, "Apple");
    addItem(&itemList, 1, "Banana");
    addItem(&itemList, 2, "Cherry");
    addItem(&itemList, 4, "Date");

    printf("Before sorting:\n");
    displayItems(&itemList);

    // Sorting the item list before binary search
    sortItems(&itemList);
    printf("After sorting:\n");
    displayItems(&itemList);

    int searchId = 2;
    int result = binarySearch(&itemList, searchId);
    if (result != -1) {
        printf("Found: ID %d, Name %s\n", itemList.items[result].id, itemList.items[result].name);
    } else {
        printf("Item with ID %d not found.\n", searchId);
    }

    searchId = 5;
    result = linearSearch(&itemList, searchId);
    if (result != -1) {
        printf("Found: ID %d, Name %s\n", itemList.items[result].id, itemList.items[result].name);
    } else {
        printf("Item with ID %d not found.\n", searchId);
    }

    return 0;
}