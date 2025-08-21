//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }
    printf("Error: item limit reached.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculateTotal(int quantity, float price) {
    return quantity * price;
}

void generateBill() {
    int total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total += calculateTotal(items[i].quantity, items[i].price);
        }
    }
    printf("Total: %.2f\n", total);
}

int main() {
    Item item1 = {"Coffee", 2, 5.0};
    addItem(item1);

    Item item2 = {"Tea", 3, 3.0};
    addItem(item2);

    Item item3 = {"Juice", 1, 4.0};
    addItem(item3);

    displayItems();

    generateBill();

    return 0;
}