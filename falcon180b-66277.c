//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    int quantity;
    float price;
};

struct item items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Cannot add more items. Maximum limit reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void display_items() {
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t\t%d\t\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void update_item(int index, char *name, int quantity, float price) {
    if (index >= num_items || index < 0) {
        printf("Invalid index.\n");
        return;
    }
    strcpy(items[index].name, name);
    items[index].quantity = quantity;
    items[index].price = price;
}

void remove_item(int index) {
    if (index >= num_items || index < 0) {
        printf("Invalid index.\n");
        return;
    }
    num_items--;
    for (int i = index; i < num_items; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].quantity = items[i+1].quantity;
        items[i].price = items[i+1].price;
    }
}

int main() {
    add_item("Paracetamol", 500, 5.00);
    add_item("Ibuprofen", 300, 7.50);
    display_items();
    update_item(0, "Panadol", 600, 6.00);
    remove_item(1);
    display_items();
    return 0;
}