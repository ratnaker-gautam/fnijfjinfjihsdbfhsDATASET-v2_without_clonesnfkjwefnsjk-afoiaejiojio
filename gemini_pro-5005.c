//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float bid;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_ITEMS];
int num_items = 0;
int num_bids = 0;

void add_item(char *name, float price) {
    if (num_items < MAX_ITEMS) {
        strcpy(items[num_items].name, name);
        items[num_items].price = price;
        num_items++;
    } else {
        printf("Too many items. Cannot add.\n");
    }
}

void add_bid(char *name, float bid) {
    if (num_bids < MAX_ITEMS) {
        strcpy(bids[num_bids].name, name);
        bids[num_bids].bid = bid;
        num_bids++;
    } else {
        printf("Too many bids. Cannot add.\n");
    }
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %.2f\n", items[i].name, items[i].price);
    }
}

void print_bids() {
    printf("Bids:\n");
    for (int i = 0; i < num_bids; i++) {
        printf("%s: %.2f\n", bids[i].name, bids[i].bid);
    }
}

void find_winner(Item item) {
    float highest_bid = -1;
    char winner[MAX_NAME_LENGTH];
    for (int i = 0; i < num_bids; i++) {
        if (bids[i].bid > highest_bid && strcmp(bids[i].name, item.name) == 0) {
            highest_bid = bids[i].bid;
            strcpy(winner, bids[i].name);
        }
    }
    if (highest_bid == -1) {
        printf("No bids for %s.\n", item.name);
    } else {
        printf("%s wins %s with a bid of %.2f.\n", winner, item.name, highest_bid);
    }
}

int main() {
    // Add some items to the auction
    add_item("Painting", 100.00);
    add_item("Sculpture", 200.00);
    add_item("Vase", 50.00);

    // Add some bids to the auction
    add_bid("Alice", 110.00);
    add_bid("Bob", 120.00);
    add_bid("Carol", 150.00);
    add_bid("Dave", 60.00);

    // Print the items and bids
    print_items();
    print_bids();

    // Find the winner for each item
    for (int i = 0; i < num_items; i++) {
        find_winner(items[i]);
    }

    return 0;
}