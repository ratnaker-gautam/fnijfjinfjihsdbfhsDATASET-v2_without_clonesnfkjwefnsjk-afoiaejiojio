//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LENGTH 20
#define MAX_STOCK 100

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int stock;
} Product;

void init_products(Product products[MAX_PRODUCTS]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        products[i].stock = 0;
    }
}

void add_product(Product *inventory, char *name, int stock) {
    for (int i = 0; i < MAX_PRODUCTS && inventory[i].name[0] != '\0'; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock += stock;
            return;
        }
    }

    for (int i = 0; i < MAX_PRODUCTS && inventory[i].name[0] == '\0'; i++) {
        strcpy(inventory[i].name, name);
        inventory[i].stock = stock;
        return;
    }

    perror("Error: Max inventory reached!");
    exit(EXIT_FAILURE);
}

void print_inventory(Product inventory[MAX_PRODUCTS]) {
    printf("\n----- SURVIVOR'S INVENTORY ------\n");

    for (int i = 0; i < MAX_PRODUCTS && inventory[i].name[0] != '\0'; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].stock);
    }
}

int main() {
    srand(time(NULL));

    Product inventory[MAX_PRODUCTS];

    init_products(inventory);

    char names[MAX_NAME_LENGTH + 1][MAX_PRODUCTS * 2];
    int stocks[MAX_PRODUCTS * 2];

    int num_items = 0;

    while (num_items < MAX_PRODUCTS * 2) {
        int rand_name_len = rand() % MAX_NAME_LENGTH + 1;
        char rand_name[rand_name_len + 1];

        for (int i = 0; i <= rand_name_len; i++) {
            rand_name[i] = rand() % 26 + 'a';
        }
        rand_name[rand_name_len] = '\0';

        int rand_stock = rand() % MAX_STOCK + 1;

        strcpy(names[num_items], rand_name);
        stocks[num_items] = rand_stock;

        add_product(inventory, rand_name, rand_stock);

        num_items++;
    }

    print_inventory(inventory);

    return 0;
}