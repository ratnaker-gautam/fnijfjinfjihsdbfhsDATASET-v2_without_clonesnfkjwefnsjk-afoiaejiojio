//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    char name[50];
    float reserve_price;
    float current_bid;
    int num_bids;
} Item;

typedef struct Auction {
    Item items[100];
    int num_items;
} Auction;

void print_item(Item item) {
    printf("Name: %s\n", item.name);
    printf("Reserve Price: %f\n", item.reserve_price);
    printf("Current Bid: %f\n", item.current_bid);
    printf("Number of Bids: %d\n", item.num_bids);
}

void print_auction(Auction auction) {
    for (int i = 0; i < auction.num_items; i++) {
        print_item(auction.items[i]);
        printf("\n");
    }
}

int main() {
    Auction auction;
    auction.num_items = 3;

    strcpy(auction.items[0].name, "Painting");
    auction.items[0].reserve_price = 100.0;
    auction.items[0].current_bid = 120.0;
    auction.items[0].num_bids = 5;

    strcpy(auction.items[1].name, "Sculpture");
    auction.items[1].reserve_price = 200.0;
    auction.items[1].current_bid = 250.0;
    auction.items[1].num_bids = 3;

    strcpy(auction.items[2].name, "Vase");
    auction.items[2].reserve_price = 50.0;
    auction.items[2].current_bid = 70.0;
    auction.items[2].num_bids = 2;

    print_auction(auction);

    return 0;
}