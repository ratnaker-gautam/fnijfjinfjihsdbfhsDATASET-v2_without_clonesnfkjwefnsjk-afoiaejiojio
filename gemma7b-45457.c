//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void add_item(char name[], int quantity, float price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void update_item(char name[], int quantity, float price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Item not found.\n");
}

void remove_item(char name[]) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }
    printf("Item not found.\n");
}

void list_items() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    add_item("Paracetamol", 10, 2.0);
    add_item("Ibuprofen", 5, 3.0);
    add_item("Tefagen", 7, 4.0);
    list_items();

    update_item("Paracetamol", 15, 2.5);
    list_items();

    remove_item("Ibuprofen");
    list_items();

    return 0;
}