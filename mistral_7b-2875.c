//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

Item inventory[MAX_ITEMS];
int count = 0;

void add_item(const char *name, int quantity, float price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    strcpy(inventory[count].name, name);
    inventory[count].quantity = quantity;
    inventory[count].price = price;
    count++;
}

void remove_item(const char *name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            count--;
            for (; i < count; i++) {
                strcpy(inventory[i].name, inventory[i+1].name);
                inventory[i].quantity = inventory[i+1].quantity;
                inventory[i].price = inventory[i+1].price;
            }
            break;
        }
    }
    if (i == count) {
        printf("Error: Item not found in inventory.\n");
    }
}

void display_inventory() {
    int i;
    printf("Current inventory:\n");
    for (i = 0; i < count; i++) {
        printf("%s: %d, %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void check_stock(const char *name, int required_quantity) {
    int i, stock = 0;
    for (i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            stock += inventory[i].quantity;
            break;
        }
    }
    if (i == count || stock < required_quantity) {
        printf("Error: Insufficient stock of %s.\n", name);
    }
}

int main() {
    add_item("Aspirin", 10, 1.5);
    add_item("BandAids", 20, 2.0);
    add_item("Ibuprofen", 5, 2.5);
    display_inventory();

    check_stock("Aspirin", 5);
    check_stock("BandAids", 30);

    remove_item("Ibuprofen");
    display_inventory();

    return 0;
}