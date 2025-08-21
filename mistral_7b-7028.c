//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
} Item;

typedef struct {
    int id;
    char location[10];
    Item item;
} Bin;

#define WAREHOUSE_SIZE 10
#define ITEM_SIZE 50
#define LOCATION_SIZE 10

Bin warehouse[WAREHOUSE_SIZE];

void initializeWarehouse() {
    int i;
    for (i = 0; i < WAREHOUSE_SIZE; i++) {
        strcpy(warehouse[i].location, "Empty");
        warehouse[i].item.stock = 0;
    }
}

int findEmptyBin() {
    int i;
    for (i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].location, "Empty") == 0) {
            return i;
        }
    }
    return -1;
}

void addItem(char *name, int qty) {
    int binIndex;

    binIndex = findEmptyBin();

    if (binIndex == -1) {
        printf("\nWarehouse is full. Cannot add %s with %d units.\n", name, qty);
        return;
    }

    strcpy(warehouse[binIndex].location, "Occupied");

    strcpy(warehouse[binIndex].item.name, name);
    warehouse[binIndex].item.stock += qty;
}

void displayBin(int binIndex) {
    printf("\nBin %d:\n", binIndex);
    printf("Location: %s\n", warehouse[binIndex].location);
    printf("Item Name: %s\n", warehouse[binIndex].item.name);
    printf("Stock: %d\n", warehouse[binIndex].item.stock);
}

void searchItem(char *name) {
    int i;
    for (i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].item.name, name) == 0) {
            displayBin(i);
            return;
        }
    }
    printf("\nItem %s not found.\n", name);
}

int main() {
    char input[100];
    int qty;
    char searchName[ITEM_SIZE];
    initializeWarehouse();

    printf("\nRetro Warehouse Management System\n");

    while (1) {
        printf("\n1. Add Item\n2. Search Item\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%s", input);

        switch (input[0]) {
            case '1':
                printf("Enter item name: ");
                scanf("%s", input);
                printf("Enter quantity: ");
                scanf("%d", &qty);
                addItem(input, qty);
                break;

            case '2':
                printf("Enter item name to search: ");
                scanf("%s", searchName);
                searchItem(searchName);
                break;

            case '3':
                printf("Exiting the system...\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}