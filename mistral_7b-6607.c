//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define PRODUCT_NAME_LENGTH 50
#define INVENTORY_SIZE 10

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

Product inventory[INVENTORY_SIZE];

void add_product(char *name, int quantity) {
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void remove_product(char *name) {
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

void display_inventory() {
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    char command[10];
    char product_name[PRODUCT_NAME_LENGTH];
    int quantity;

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        inventory[i].quantity = 0;
    }

    while (1) {
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            scanf("%s%d", product_name, &quantity);
            add_product(product_name, quantity);
        } else if (strcmp(command, "remove") == 0) {
            scanf("%s", product_name);
            remove_product(product_name);
        } else if (strcmp(command, "display") == 0) {
            display_inventory();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}