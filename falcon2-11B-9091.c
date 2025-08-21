//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 8
#define MAX_QUANTITY_LEN 5

typedef struct store {
    int id;
    char name[MAX_NAME_LEN + 1];
} Store;

typedef struct item {
    int id;
    char name[MAX_NAME_LEN + 1];
    float price;
    int quantity;
} Item;

int main() {
    Store stores[MAX_STORES];
    Item items[MAX_ITEMS];
    int num_stores = 0;
    int num_items = 0;

    // Initialize the stores array
    for (int i = 0; i < MAX_STORES; i++) {
        stores[i].id = 0;
        strncpy(stores[i].name, "", MAX_NAME_LEN);
    }

    // Initialize the items array
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = 0;
        strncpy(items[i].name, "", MAX_NAME_LEN);
        items[i].price = 0.0;
        items[i].quantity = 0;
    }

    // Add stores
    printf("Enter the number of stores: ");
    int num_stores_input;
    scanf("%d", &num_stores_input);

    if (num_stores_input > MAX_STORES) {
        printf("Maximum number of stores exceeded.\n");
        return 1;
    }

    for (int i = 0; i < num_stores_input; i++) {
        printf("Enter store name: ");
        char store_name[MAX_NAME_LEN + 1];
        scanf("%s", store_name);

        if (strlen(store_name) > MAX_NAME_LEN) {
            printf("Store name is too long.\n");
            continue;
        }

        stores[i].id = i + 1;
        strncpy(stores[i].name, store_name, MAX_NAME_LEN);
    }

    // Add items
    printf("Enter the number of items: ");
    int num_items_input;
    scanf("%d", &num_items_input);

    if (num_items_input > MAX_ITEMS) {
        printf("Maximum number of items exceeded.\n");
        return 1;
    }

    for (int i = 0; i < num_items_input; i++) {
        printf("Enter item name: ");
        char item_name[MAX_NAME_LEN + 1];
        scanf("%s", item_name);

        if (strlen(item_name) > MAX_NAME_LEN) {
            printf("Item name is too long.\n");
            continue;
        }

        printf("Enter item price: ");
        char price_str[MAX_PRICE_LEN + 1];
        scanf("%s", price_str);

        if (strlen(price_str) > MAX_PRICE_LEN) {
            printf("Price is too long.\n");
            continue;
        }

        printf("Enter item quantity: ");
        char quantity_str[MAX_QUANTITY_LEN + 1];
        scanf("%s", quantity_str);

        if (strlen(quantity_str) > MAX_QUANTITY_LEN) {
            printf("Quantity is too long.\n");
            continue;
        }

        float price = atof(price_str);
        int quantity = atoi(quantity_str);

        items[i].id = i + 1;
        strncpy(items[i].name, item_name, MAX_NAME_LEN);
        items[i].price = price;
        items[i].quantity = quantity;
    }

    // Print stores
    for (int i = 0; i < num_stores_input; i++) {
        printf("Store %d: %s\n", i + 1, stores[i].name);
    }

    // Print items
    for (int i = 0; i < num_items_input; i++) {
        printf("Item %d: %s - $%.2f (Quantity: %d)\n", i + 1, items[i].name, items[i].price, items[i].quantity);
    }

    return 0;
}