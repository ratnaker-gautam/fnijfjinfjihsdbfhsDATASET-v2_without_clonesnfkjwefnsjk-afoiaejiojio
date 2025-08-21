//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
    float price;
} Item;

typedef struct {
    int id;
    Item items[10];
    int num_items;
} Inventory;

void add_item(Inventory* inv, char name[], int stock, float price) {
    for (int i = 0; i < inv->num_items; i++) {
        if (strcmp(name, inv->items[i].name) == 0) {
            inv->items[i].stock += stock;
            return;
        }
    }

    strcpy(inv->items[inv->num_items].name, name);
    inv->items[inv->num_items].stock = stock;
    inv->items[inv->num_items].price = price;
    inv->num_items++;
}

void display_inventory(Inventory inv) {
    printf("\n------------------------------------\n");
    printf("|          Medieval Store          |\n");
    printf("------------------------------------\n");
    printf("| ID | Item Name           | Stock |\n");
    printf("------------------------------------\n");

    for (int i = 0; i < inv.num_items; i++) {
        printf("| %2d | %-20s | %5d |\n", i + 1, inv.items[i].name, inv.items[i].stock);
    }

    printf("------------------------------------\n");
}

int main() {
    Inventory my_store = {0};

    add_item(&my_store, "Amber", 20, 5.0);
    add_item(&my_store, "Saffron", 15, 10.0);
    add_item(&my_store, "Garlic", 30, 2.5);
    add_item(&my_store, "Ginger", 25, 3.5);

    display_inventory(my_store);

    return 0;
}