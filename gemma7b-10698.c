//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct item {
    char name[50];
    int quantity;
    float price;
} item_t;

item_t items[MAX_ITEMS];

void add_item(char *name, int quantity, float price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void print_items() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void update_quantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void delete_item(char *name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            break;
        }
    }
}

int main() {
    add_item("Apple", 10, 1.20);
    add_item("Banana", 5, 0.80);
    add_item("Orange", 7, 0.90);

    print_items();

    update_quantity("Apple", 15);

    print_items();

    delete_item("Banana");

    print_items();

    return 0;
}