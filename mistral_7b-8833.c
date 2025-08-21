//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct product {
    char name[MAX_NAME_LENGTH + 1];
    int stock;
    struct product *next;
} Product;

Product inventory[MAX_PRODUCTS];

void add_product(char *name, int stock) {
    int i;
    Product *new_product, *current;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock == 0) {
            new_product = (Product *) malloc(sizeof(Product));
            strcpy(new_product->name, name);
            new_product->stock = stock;
            new_product->next = &inventory[i];
            inventory[i] = *new_product;
            break;
        }
    }

    if (i == MAX_PRODUCTS) {
        printf("Error: No more space for new product.\n");
        return;
    }

    new_product = (Product *) malloc(sizeof(Product));
    strcpy(new_product->name, name);
    new_product->stock = stock;
    new_product->next = NULL;

    current = &inventory[i];
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_product;
}

void remove_product(char *name) {
    int i;
    Product *current, *previous;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].stock > 0) {
                inventory[i].stock--;
                return;
            } else {
                current = &inventory[i];
                previous = current->next;
                free(current);
                current = previous;
                break;
            }
        }
        previous = &inventory[i];
    }

    printf("Error: Product not found.\n");
}

void display_inventory() {
    int i;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    char command[10], name[MAX_NAME_LENGTH];
    int stock, i;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].stock = 0;
    }

    while (1) {
        printf("Enter command (add/remove/display/exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            printf("Enter product name: ");
            scanf("%s", name);
            printf("Enter stock: ");
            scanf("%d", &stock);
            add_product(name, stock);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter product name: ");
            scanf("%s", name);
            remove_product(name);
        } else if (strcmp(command, "display") == 0) {
            display_inventory();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}