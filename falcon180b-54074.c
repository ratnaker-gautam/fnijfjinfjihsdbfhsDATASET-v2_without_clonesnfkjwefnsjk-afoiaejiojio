//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int quantity;
    float price;
    int reorder_level;
} ReorderItem;

int main() {
    Item items[MAX_ITEMS];
    ReorderItem reorder_items[MAX_ITEMS];
    int num_items = 0;

    // Initialize items
    strcpy(items[num_items].name, "Aspirin");
    items[num_items].quantity = 200;
    items[num_items].price = 0.50;
    num_items++;

    strcpy(items[num_items].name, "Ibuprofen");
    items[num_items].quantity = 150;
    items[num_items].price = 0.75;
    num_items++;

    // Initialize reorder items
    strcpy(reorder_items[num_items].name, "Aspirin");
    reorder_items[num_items].quantity = 100;
    reorder_items[num_items].price = 0.50;
    reorder_items[num_items].reorder_level = 50;
    num_items++;

    strcpy(reorder_items[num_items].name, "Ibuprofen");
    reorder_items[num_items].quantity = 75;
    reorder_items[num_items].price = 0.75;
    reorder_items[num_items].reorder_level = 25;
    num_items++;

    // Print items
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Name: %s\n", items[i].name);
        printf("Quantity: %d\n", items[i].quantity);
        printf("Price: $%.2f\n\n", items[i].price);
    }

    // Print reorder items
    printf("Reorder Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Name: %s\n", reorder_items[i].name);
        printf("Quantity: %d\n", reorder_items[i].quantity);
        printf("Price: $%.2f\n", reorder_items[i].price);
        printf("Reorder Level: %d\n\n", reorder_items[i].reorder_level);
    }

    return 0;
}