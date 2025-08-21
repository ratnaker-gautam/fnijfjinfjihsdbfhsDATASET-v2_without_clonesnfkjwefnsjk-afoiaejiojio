//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void removeItem(char name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %f, %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int main() {
    Item item1 = {"Coffee", 5.0, 10};
    addItem(item1);

    Item item2 = {"Tea", 3.0, 5};
    addItem(item2);

    displayItems();

    removeItem("Coffee");

    displayItems();

    return 0;
}