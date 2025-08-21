//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ITEMS 100
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10
typedef struct {
    char name[MAX_NAME_LEN];
    int price;
} item_t;
typedef struct {
    int num_items;
    item_t items[MAX_ITEMS];
} inventory_t;
void add_item(inventory_t* inv, const char* name, int price) {
    if (inv->num_items < MAX_ITEMS) {
        if (strlen(name) > MAX_NAME_LEN - 1 || strlen(name) == 0) {
            printf("Invalid item name\n");
            return;
        }
        if (price < 0 || price > 999) {
            printf("Invalid item price\n");
            return;
        }
        strcpy(inv->items[inv->num_items].name, name);
        inv->items[inv->num_items].price = price;
        inv->num_items++;
    } else {
        printf("Inventory is full\n");
    }
}
void remove_item(inventory_t* inv, const char* name) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            if (i == 0) {
                memmove(&inv->items[i + 1], &inv->items[i], (inv->num_items - i) * sizeof(item_t));
                inv->num_items--;
                return;
            } else {
                memmove(&inv->items[i], &inv->items[i - 1], (i - 1) * sizeof(item_t));
                inv->num_items--;
                return;
            }
        }
    }
    printf("Item not found\n");
}
void list_items(inventory_t* inv) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        printf("%s: %d\n", inv->items[i].name, inv->items[i].price);
    }
}
int main() {
    inventory_t inv;
    inv.num_items = 0;
    add_item(&inv, "Apple", 1.99);
    add_item(&inv, "Banana", 0.99);
    add_item(&inv, "Orange", 2.99);
    remove_item(&inv, "Banana");
    list_items(&inv);
    return 0;
}