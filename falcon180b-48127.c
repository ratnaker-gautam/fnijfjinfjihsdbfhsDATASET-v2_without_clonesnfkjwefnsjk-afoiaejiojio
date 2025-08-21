//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} item_t;

item_t items[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Inventory full.\n");
        return;
    }
    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    items[num_items].quantity = quantity;
    num_items++;
}

void remove_item(char* name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            num_items--;
            memmove(&items[i], &items[i+1], sizeof(item_t) * (num_items - i));
            break;
        }
    }
}

void update_item(char* name, int quantity) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void display_inventory() {
    printf("Inventory:\n");
    printf("Name\tQuantity\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%d\n", items[i].name, items[i].quantity);
    }
}

int main() {
    add_item("Apples", 100);
    add_item("Oranges", 50);
    add_item("Bananas", 25);
    display_inventory();

    remove_item("Oranges");
    display_inventory();

    update_item("Apples", 75);
    display_inventory();

    return 0;
}