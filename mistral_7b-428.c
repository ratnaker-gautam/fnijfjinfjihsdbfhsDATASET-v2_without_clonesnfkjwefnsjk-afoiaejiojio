//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Product;

Product inventory[MAX_PRODUCTS];

void init_store() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].stock = 0;
    }
}

void add_product(char name[], int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = quantity;
            break;
        }
    }
}

void update_stock(char name[], int quantity_change) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock += quantity_change;
            break;
        }
    }
}

void display_inventory() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

void delete_product(char name[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock = 0;
            break;
        }
    }
}

int main() {
    init_store();

    char command[10], name[MAX_NAME_LEN], temp[MAX_NAME_LEN];
    int quantity, index, choice;

    while (1) {
        printf("Enter command (add/update/display/delete/exit): ");
        scanf("%s", command);

        switch (command[0]) {
            case 'a':
                printf("Enter product name and quantity: ");
                scanf("%s%d", name, &quantity);
                add_product(name, quantity);
                break;

            case 'u':
                printf("Enter product name and quantity change: ");
                scanf("%s%d", name, &quantity);
                update_stock(name, quantity);
                break;

            case 'd':
                printf("Enter product name to delete: ");
                scanf("%s", name);
                delete_product(name);
                break;

            case 'v':
                display_inventory();
                break;

            case 'e':
                exit(0);

            default:
                printf("Invalid command!\n");
                break;
        }
    }

    return 0;
}