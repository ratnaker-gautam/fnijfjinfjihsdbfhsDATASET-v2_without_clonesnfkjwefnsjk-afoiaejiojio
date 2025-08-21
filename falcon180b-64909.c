//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    int quantity;
} Item;

typedef struct {
    char *name;
    int quantity;
    float price;
} Product;

typedef struct {
    char *name;
    int quantity;
    float price;
    int reorder_level;
} Inventory;

void add_item(Item *item, int quantity) {
    item->quantity += quantity;
}

void remove_item(Item *item, int quantity) {
    item->quantity -= quantity;
    if (item->quantity < 0) {
        printf("Error: Trying to remove more items than available.\n");
    }
}

void print_item(Item item) {
    printf("Name: %s, Quantity: %d\n", item.name, item.quantity);
}

void add_product(Product *product, int quantity) {
    product->quantity += quantity;
}

void remove_product(Product *product, int quantity) {
    product->quantity -= quantity;
    if (product->quantity < 0) {
        printf("Error: Trying to remove more products than available.\n");
    }
}

void print_product(Product product) {
    printf("Name: %s, Quantity: %d, Price: $%.2f\n", product.name, product.quantity, product.price);
}

void add_inventory(Inventory *inventory, int quantity) {
    inventory->quantity += quantity;
}

void remove_inventory(Inventory *inventory, int quantity) {
    inventory->quantity -= quantity;
    if (inventory->quantity < inventory->reorder_level) {
        printf("Low inventory alert: %s has only %d items left.\n", inventory->name, inventory->quantity);
    }
}

void print_inventory(Inventory inventory) {
    printf("Name: %s, Quantity: %d, Price: $%.2f, Reorder Level: %d\n", inventory.name, inventory.quantity, inventory.price, inventory.reorder_level);
}

int main() {
    Item item1 = {"Apple", 10};
    Item item2 = {"Banana", 20};

    Product product1 = {"Apple", 10, 1.00};
    Product product2 = {"Banana", 20, 2.00};

    Inventory inventory1 = {"Apple", 10, 1.00, 5};
    Inventory inventory2 = {"Banana", 20, 2.00, 10};

    add_item(&item1, 5);
    remove_item(&item2, 15);

    add_product(&product1, 5);
    remove_product(&product2, 15);

    add_inventory(&inventory1, 5);
    remove_inventory(&inventory2, 15);

    print_item(item1);
    print_item(item2);

    print_product(product1);
    print_product(product2);

    print_inventory(inventory1);
    print_inventory(inventory2);

    return 0;
}