//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    int price;
} item;

item items[MAX_ITEMS];
int num_items = 0;

void add_item(item new_item) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }
    strcpy(items[num_items].name, new_item.name);
    items[num_items].quantity = new_item.quantity;
    items[num_items].price = new_item.price;
    num_items++;
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    num_items--;
    for (int i = index; i < num_items; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].quantity = items[i+1].quantity;
        items[i].price = items[i+1].price;
    }
}

void update_item(int index, item new_item) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    strcpy(items[index].name, new_item.name);
    items[index].quantity = new_item.quantity;
    items[index].price = new_item.price;
}

void display_items() {
    printf("Item\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%d\t%d\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Initialize items
    items[0].name[0] = '\0';
    items[0].quantity = 0;
    items[0].price = 0;
    num_items = 1;

    // Example usage
    add_item((item) {"Aspirin", 100, 10});
    add_item((item) {"Ibuprofen", 50, 15});
    display_items();

    remove_item(1);
    display_items();

    update_item(0, (item) {"Acetaminophen", 200, 8});
    display_items();

    return 0;
}