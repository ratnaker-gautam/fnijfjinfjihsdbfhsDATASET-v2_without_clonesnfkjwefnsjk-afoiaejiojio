//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BID 1000

typedef struct item {
    char name[20];
    int quantity;
    int reserve_price;
    int current_bid;
} item_t;

item_t items[MAX_ITEMS];

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].reserve_price = 0;
        items[i].current_bid = 0;
    }
}

void add_item(char *name, int quantity, int reserve_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].reserve_price = reserve_price;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void bid_on_item(char *name, int bid) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].current_bid = bid;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    initialize_items();

    // Add items
    add_item("Gold Coin", 10, 200);
    add_item("Silver Coin", 5, 150);
    add_item("Bronze Coin", 7, 100);

    // Bid on items
    bid_on_item("Gold Coin", 120);
    bid_on_item("Silver Coin", 130);

    // Print items
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: %d, Current Bid: %d\n", items[i].name, items[i].quantity, items[i].current_bid);
    }

    return 0;
}