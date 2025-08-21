//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
} InventoryItem;

InventoryItem inventory[MAX_ITEMS];
int num_items = 0;

void init_warehouse() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i].quantity = 0;
    }
}

int add_item(char *name, int qty) {
    if (num_items >= MAX_ITEMS) {
        printf("Warehouse is full.\n");
        return -1;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = qty;
    num_items++;

    printf("%s added successfully.\n", name);
    return num_items - 1;
}

int remove_item(char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            memmove(&inventory[i], &inventory[i + 1],
                    (num_items - i - 1) * sizeof(InventoryItem));
            num_items--;
            printf("%s removed successfully.\n", name);
            return i;
        }
    }

    printf("%s not found in the inventory.\n", name);
    return -1;
}

void display_inventory() {
    printf("\nCurrent inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    init_warehouse();

    char command[20];
    char name[50];
    int qty;

    while (1) {
        printf("\nEnter command (add|remove|display|quit): ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            break;
        }

        switch (*command) {
        case 'a':
        case 'A':
            printf("Enter item name: ");
            scanf("%s", name);
            printf("Enter quantity: ");
            scanf("%d", &qty);
            add_item(name, qty);
            break;

        case 'r':
        case 'R':
            printf("Enter item name: ");
            scanf("%s", name);
            remove_item(name);
            break;

        case 'd':
        case 'D':
            display_inventory();
            break;

        default:
            printf("Invalid command.\n");
        }
    }

    return 0;
}