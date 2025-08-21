//Falcon-180B DATASET v1.0 Category: Memory management ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in memory
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct {
    char name[50];
    int value;
} Item;

// Define the global memory pool
Item memoryPool[MAX_ITEMS];

// Define the number of items currently in memory
int numItems = 0;

// Function to initialize the memory pool
void initMemoryPool() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(memoryPool[i].name, "");
        memoryPool[i].value = 0;
    }
    numItems = 0;
}

// Function to add an item to memory
void addItem(char* name, int value) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Memory is full.\n");
        return;
    }
    strcpy(memoryPool[numItems].name, name);
    memoryPool[numItems].value = value;
    numItems++;
}

// Function to remove an item from memory
void removeItem(int index) {
    if (index >= numItems || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }
    numItems--;
    for (int i = index; i < numItems; i++) {
        memoryPool[i] = memoryPool[i+1];
    }
}

// Function to display all items in memory
void displayItems() {
    printf("Items in memory:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s (%d)\n", memoryPool[i].name, memoryPool[i].value);
    }
}

// Main function
int main() {
    initMemoryPool();
    addItem("Food", 10);
    addItem("Water", 5);
    addItem("Ammo", 20);
    displayItems();
    removeItem(1);
    displayItems();
    return 0;
}