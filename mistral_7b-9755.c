//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: lively
#include <stdio.h>
#include <string.h>
#define MAX_ITEMS 10
#define MAX_NAME_LEN 30
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];

void initWarehouse() {
    printf("\nWelcome to the Warehouse Management System!\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(warehouse[i].name, "Empty");
        warehouse[i].quantity = 0;
        printf("Shelf %d initialized: %s, Quantity: %d\n", i + 1, warehouse[i].name, warehouse[i].quantity);
    }
}

void addItem(char* name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(warehouse[i].name, "Empty") == 0) {
            strcpy(warehouse[i].name, name);
            warehouse[i].quantity += quantity;
            printf("Item %s, Quantity: %d added to Shelf %d\n", name, quantity, i + 1);
            break;
        }
    }
}

void removeItem(char* name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            if (warehouse[i].quantity >= quantity) {
                warehouse[i].quantity -= quantity;
                printf("Item %s, Quantity: %d removed from Shelf %d\n", name, quantity, i + 1);
            } else {
                printf("Error: Insufficient quantity of %s on Shelf %d\n", name, i + 1);
            }
            break;
        }
    }
}

void displayStock() {
    printf("\nCurrent Stock Levels:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(warehouse[i].name, "Empty") != 0) {
            printf("Shelf %d: %s, Quantity: %d\n", i + 1, warehouse[i].name, warehouse[i].quantity);
        }
    }
}

int main() {
    initWarehouse();

    int choice;
    char name[MAX_NAME_LEN];
    int quantity;

    while (1) {
        printf("\n1. Add Item\n2. Remove Item\n3. Display Stock\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Item Name: ");
                scanf("%s", name);
                printf("Enter Quantity: ");
                scanf("%d", &quantity);
                addItem(name, quantity);
                break;
            case 2:
                printf("Enter Item Name: ");
                scanf("%s", name);
                printf("Enter Quantity to Remove: ");
                scanf("%d", &quantity);
                removeItem(name, quantity);
                break;
            case 3:
                displayStock();
                break;
            case 4:
                printf("Exiting the Warehouse Management System...\n");
                return 0;
            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}