//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 100000

struct item {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
};

struct item items[MAX_ITEMS];

int num_items = 0;

void add_item(char* name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Cannot add more items.\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    items[num_items].quantity = quantity;
    items[num_items].price = price;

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

void display_items() {
    printf("Item Name\tQuantity\tPrice\n");

    for (int i = 0; i < num_items; i++) {
        printf("%-20s\t%d\t\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    add_item("Aspirin", 100, 2.99);
    add_item("Ibuprofen", 50, 3.49);
    add_item("Tylenol", 75, 4.99);

    display_items();

    remove_item(1);

    display_items();

    return 0;
}