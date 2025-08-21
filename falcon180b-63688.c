//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} item;

void add_item(item* items, int count, char* name, int quantity, double price) {
    if (count >= MAX_ITEMS) {
        printf("Error: cannot add more items\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LEN);
    items[count].quantity = quantity;
    items[count].price = price;
    printf("Item added successfully\n");
}

void remove_item(item* items, int count, char* name) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item removed successfully\n");
            memmove(&items[i], &items[i+1], (count - i - 1) * sizeof(item));
            count--;
            break;
        }
    }
}

void update_item(item* items, int count, char* name, int quantity, double price) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item updated successfully\n");
            items[i].quantity = quantity;
            items[i].price = price;
            break;
        }
    }
}

void display_items(item* items, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s - %d in stock - $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    item items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Apples", 100, 1.00);
    add_item(items, count, "Oranges", 50, 0.75);
    add_item(items, count, "Bananas", 25, 0.50);

    display_items(items, count);

    remove_item(items, count, "Oranges");

    display_items(items, count);

    update_item(items, count, "Apples", 75, 1.25);

    display_items(items, count);

    return 0;
}