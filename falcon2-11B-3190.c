//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct {
    int id;
    char name[50];
    double price;
} Item;

Item items[MAX_ITEMS];
int numItems = 0;

void addItem(Item *item) {
    if (numItems < MAX_ITEMS) {
        items[numItems] = *item;
        numItems++;
    }
}

void removeItem(int id) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (items[i].id == id) {
            numItems--;
            for (int j = i; j < numItems; j++) {
                items[j] = items[j + 1];
            }
            break;
        }
    }
}

void viewItems() {
    int i;
    for (i = 0; i < numItems; i++) {
        printf("ID: %d, Name: %s, Price: $%.2f\n", items[i].id, items[i].name, items[i].price);
    }
}

void updatePrice(int id, double newPrice) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (items[i].id == id) {
            items[i].price = newPrice;
            break;
        }
    }
}

int findHighestPrice() {
    int highestPrice = 0;
    int i;
    for (i = 0; i < numItems; i++) {
        if (items[i].price > highestPrice) {
            highestPrice = items[i].price;
        }
    }
    return highestPrice;
}

int main() {
    Item item;
    item.id = 1;
    strcpy(item.name, "Widget");
    item.price = 19.99;
    addItem(&item);
    viewItems();

    item.id = 2;
    strcpy(item.name, "Gizmo");
    item.price = 29.99;
    addItem(&item);
    viewItems();

    printf("Removing item with ID 2\n");
    removeItem(2);
    viewItems();

    printf("Updating price of item with ID 1 to $29.99\n");
    updatePrice(1, 29.99);
    viewItems();

    printf("Item with highest price has ID %d and price $%.2f\n", findHighestPrice(), findHighestPrice());

    return 0;
}