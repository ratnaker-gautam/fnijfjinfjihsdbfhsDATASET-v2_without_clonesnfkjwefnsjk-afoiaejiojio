//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} ITEM;

ITEM items[MAX_ITEMS];
int num_items = 0;

void addItem(char *name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void removeItem(int index) {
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

void updateItem(int index, char *name, int quantity, float price) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    strcpy(items[index].name, name);
    items[index].quantity = quantity;
    items[index].price = price;
}

void displayItems() {
    printf("Item\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    addItem("Aspirin", 100, 0.50);
    addItem("Band-Aid", 50, 0.25);
    addItem("Cough Syrup", 20, 2.00);
    displayItems();

    removeItem(2);
    displayItems();

    updateItem(0, "Acetaminophen", 200, 0.75);
    displayItems();

    return 0;
}