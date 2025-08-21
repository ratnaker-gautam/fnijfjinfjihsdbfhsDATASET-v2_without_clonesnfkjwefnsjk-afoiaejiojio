//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void add_item(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void update_item(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void remove_item(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    add_item("Paracetamol", 10, 2.0f);
    update_item("Paracetamol", 15, 2.5f);
    remove_item("Paracetamol");

    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }

    return 0;
}