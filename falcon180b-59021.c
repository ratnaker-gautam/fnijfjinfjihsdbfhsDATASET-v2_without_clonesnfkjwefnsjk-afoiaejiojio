//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int quantity;
    double price;
} item_t;

item_t inventory[MAX_ITEMS];
int num_items;

void add_item(item_t* new_item) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    memcpy(&inventory[num_items], new_item, sizeof(item_t));
    num_items++;
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    num_items--;
    for (int i = index; i < num_items; i++) {
        memcpy(&inventory[i], &inventory[i+1], sizeof(item_t));
    }
}

void display_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %s - %d units - $%.2f\n", i+1, inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
    }
}

void search_item(char* query) {
    printf("Search results:\n");
    int count = 0;
    for (int i = 0; i < num_items; i++) {
        if (strstr(inventory[i].name, query)!= NULL || strstr(inventory[i].description, query)!= NULL) {
            printf("%d. %s - %s - %d units - $%.2f\n", i+1, inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
            count++;
        }
    }
    if (count == 0) {
        printf("No results found.\n");
    }
}

int main() {
    item_t new_item = {"Example Item", "This is an example item.", 10, 9.99};
    add_item(&new_item);

    display_inventory();

    search_item("example");

    remove_item(0);

    display_inventory();

    return 0;
}