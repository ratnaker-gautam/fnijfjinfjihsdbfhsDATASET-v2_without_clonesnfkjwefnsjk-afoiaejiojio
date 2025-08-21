//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float starting_price;
    float current_price;
    struct Bidder *highest_bidder;
} Item;

typedef struct Bidder {
    char name[20];
    float bid;
    struct Bidder *next;
} Bidder;

Item items[MAX_ITEMS];
Bidder *highest_bidder = NULL;

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].starting_price = 0.0f;
        items[i].current_price = 0.0f;
        items[i].highest_bidder = NULL;
    }
}

void addItem(char *name, int quantity, float starting_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].starting_price = starting_price;
            items[i].current_price = starting_price;
            items[i].highest_bidder = NULL;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void placeBid(char *name, float bid) {
    Bidder *new_bidder = malloc(sizeof(Bidder));
    strcpy(new_bidder->name, name);
    new_bidder->bid = bid;
    new_bidder->next = highest_bidder;
    highest_bidder = new_bidder;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].current_price = bid;
            items[i].highest_bidder = new_bidder;
        }
    }
}

void auction() {
    printf("Auction begins!\n");

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item: %s, Quantity: %d, Starting Price: %.2f\n", items[i].name, items[i].quantity, items[i].starting_price);

        printf("Current Bid: %.2f, Highest Bidder: %s\n", items[i].current_price, items[i].highest_bidder->name);

        printf("Place a Bid: ");
        char name[20];
        float bid;
        scanf("%s %f", name, &bid);

        placeBid(name, bid);
    }

    printf("Auction ends.\n");
}

int main() {
    initializeItems();

    addItem("Laptop", 10, 500.0f);
    addItem("Smartphone", 5, 200.0f);
    addItem("Watch", 2, 100.0f);

    auction();

    return 0;
}