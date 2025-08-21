//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    char name[256];
    float current_bid;
    float reserve_price;
    unsigned int bidder_id;
} Item;

typedef struct Auction {
    Item items[10];
    unsigned int num_items;
    unsigned int current_bidder_id;
} Auction;

Auction auction;

void initializeAuction() {
    auction.num_items = 0;
    auction.current_bidder_id = 0;
}

void addItem(char *name, float reserve_price) {
    strcpy(auction.items[auction.num_items].name, name);
    auction.items[auction.num_items].current_bid = 0.0;
    auction.items[auction.num_items].reserve_price = reserve_price;
    auction.items[auction.num_items].bidder_id = 0;
    auction.num_items++;
}

void bidOnItem(unsigned int item_id, float bid) {
    if (bid > auction.items[item_id].current_bid && bid >= auction.items[item_id].reserve_price) {
        auction.items[item_id].current_bid = bid;
        auction.items[item_id].bidder_id = auction.current_bidder_id;
    }
}

void printAuction() {
    for (unsigned int i = 0; i < auction.num_items; i++) {
        printf("Item: %s\n", auction.items[i].name);
        printf("Current bid: %.2f\n", auction.items[i].current_bid);
        printf("Reserve price: %.2f\n", auction.items[i].reserve_price);
        printf("Bidder ID: %u\n\n", auction.items[i].bidder_id);
    }
}

int main() {
    initializeAuction();

    addItem("Painting", 1000.0);
    addItem("Sculpture", 2000.0);
    addItem("Vase", 500.0);

    auction.current_bidder_id = 1;

    bidOnItem(0, 1100.0);
    bidOnItem(1, 2100.0);
    bidOnItem(2, 600.0);

    printAuction();

    return 0;
}