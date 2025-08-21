//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 1000
#define KEY_LENGTH 50

typedef struct Product {
    char name[KEY_LENGTH];
    int quantity;
    float price;
} Product;

int hash(char *key) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += tolower((unsigned char)key[i]);
    }
    hash %= TABLE_SIZE;
    return hash;
}

void init_table(Product *table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].quantity = 0;
    }
}

void add_product(Product *table, char *name, int quantity, float price) {
    int index = hash(name);
    if (table[index].quantity > 0) {
        printf("Error: Product already exists.\n");
        return;
    }
    strcpy(table[index].name, name);
    table[index].quantity = quantity;
    table[index].price = price;
}

void remove_product(Product *table, char *name) {
    int index = hash(name);
    if (table[index].quantity <= 0) {
        printf("Error: Product not found.\n");
        return;
    }
    table[index].quantity = 0;
}

void update_product(Product *table, char *name, int new_quantity, float new_price) {
    int index = hash(name);
    if (table[index].quantity <= 0) {
        printf("Error: Product not found.\n");
        return;
    }
    table[index].quantity = new_quantity;
    table[index].price = new_price;
}

void search_product(Product *table, char *name) {
    int index = hash(name);
    if (table[index].quantity <= 0) {
        printf("Error: Product not found.\n");
        return;
    }
    printf("Name: %s, Quantity: %d, Price: %.2f\n", table[index].name, table[index].quantity, table[index].price);
}

int main() {
    Product inventory[TABLE_SIZE];
    char command[10], name[KEY_LENGTH];
    int quantity, index;
    float price;

    init_table(inventory);

    while (1) {
        printf("Enter command (add/remove/update/search/exit): ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        switch (*command) {
            case 'a':
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                printf("Enter price: ");
                scanf("%f", &price);
                add_product(inventory, name, quantity, price);
                break;
            case 'r':
                printf("Enter product name: ");
                scanf("%s", name);
                remove_product(inventory, name);
                break;
            case 'u':
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter new quantity: ");
                scanf("%d", &quantity);
                printf("Enter new price: ");
                scanf("%f", &price);
                update_product(inventory, name, quantity, price);
                break;
            case 's':
                printf("Enter product name: ");
                scanf("%s", name);
                search_product(inventory, name);
                break;
            default:
                printf("Invalid command.\n");
        }
    }

    return 0;
}