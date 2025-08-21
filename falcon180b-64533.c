//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    int location;
} Item;

void addItem(Item *items, int count, char *name, int quantity, int location) {
    if (count >= MAX_SIZE) {
        printf("Error: Maximum capacity reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].quantity = quantity;
    items[count].location = location;

    printf("Item added successfully.\n");
}

void displayItems(Item *items, int count) {
    printf("Item Name\tQuantity\tLocation\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t%d\n", items[i].name, items[i].quantity, items[i].location);
    }
}

int main() {
    Item items[MAX_SIZE];
    int count = 0;

    while (1) {
        printf("\nWarehouse Management System\n");
        printf("1. Add item\n2. Display items\n3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_SIZE];
            int quantity, location;

            printf("Enter item name: ");
            scanf("%s", name);

            printf("Enter quantity: ");
            scanf("%d", &quantity);

            printf("Enter location: ");
            scanf("%d", &location);

            addItem(items, count, name, quantity, location);
            break;

        case 2:
            displayItems(items, count);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}