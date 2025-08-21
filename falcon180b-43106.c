//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

void addItem(Item items[], int size, char name[MAX_SIZE], int quantity, float price) {
    if(size >= MAX_SIZE) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }

    strcpy(items[size].name, name);
    items[size].quantity = quantity;
    items[size].price = price;

    printf("Item '%s' added to the warehouse.\n", name);
}

void removeItem(Item items[], int size, char name[MAX_SIZE]) {
    int i;

    for(i=0; i<size; i++) {
        if(strcmp(items[i].name, name) == 0) {
            printf("Item '%s' removed from the warehouse.\n", name);
            size--;

            for(int j=i; j<size; j++) {
                strcpy(items[j].name, items[j+1].name);
                items[j].quantity = items[j+1].quantity;
                items[j].price = items[j+1].price;
            }

            break;
        }
    }
}

void displayItems(Item items[], int size) {
    printf("Warehouse contents:\n");

    for(int i=0; i<size; i++) {
        printf("%-20s %d units $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item warehouse[MAX_SIZE];
    int size = 0;

    addItem(warehouse, size, "Roses", 12, 3.99);
    addItem(warehouse, size, "Chocolates", 6, 9.99);
    addItem(warehouse, size, "Teddy Bear", 3, 19.99);

    displayItems(warehouse, size);

    removeItem(warehouse, size, "Roses");

    displayItems(warehouse, size);

    return 0;
}