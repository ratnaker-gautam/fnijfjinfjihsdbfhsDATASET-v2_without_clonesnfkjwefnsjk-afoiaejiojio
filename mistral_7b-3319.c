//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: dynamic
#include <stdio.h>
#include <string.h>

#define WAREHOUSE_SIZE 100

typedef struct {
    int code;
    char name[50];
    int quantity;
    float price;
} item;

item warehouse[WAREHOUSE_SIZE];
int emptySlots = WAREHOUSE_SIZE;

item* searchItem(int code) {
    for (int i = 0; i < emptySlots; i++) {
        if (warehouse[i].code == code) {
            return &warehouse[i];
        }
    }
    return NULL;
}

void addItem(item newItem) {
    if (emptySlots > 0) {
        warehouse[--emptySlots] = newItem;
        printf("Item added successfully!\n");
    } else {
        printf("Warehouse is full!\n");
    }
}

void updatePrice(int code, float newPrice) {
    item* itemPtr = searchItem(code);

    if (itemPtr != NULL) {
        itemPtr->price = newPrice;
        printf("Price updated successfully!\n");
    } else {
        printf("Item not found in the warehouse!\n");
    }
}

void displayWarehouse() {
    printf("\nWAREHOUSE INVENTORY:\n");

    for (int i = 0; i < emptySlots; i++) {
        printf("\nCode: %d", warehouse[i].code);
        printf("\nName: %s", warehouse[i].name);
        printf("\nQuantity: %d", warehouse[i].quantity);
        printf("\nPrice: %.2f", warehouse[i].price);
    }
}

int main() {
    item newItem = {1, "Laptop", 10, 500.00};

    addItem(newItem);
    displayWarehouse();

    updatePrice(1, 600.00);
    displayWarehouse();

    return 0;
}