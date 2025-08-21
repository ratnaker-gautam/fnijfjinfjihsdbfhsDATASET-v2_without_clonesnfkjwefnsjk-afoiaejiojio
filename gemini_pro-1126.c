//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

struct Item {
    char name[50];
    int starting_bid;
    int current_bid;
    int num_bids;
    char highest_bidder[50];
};

struct Auction {
    struct Item items[MAX_ITEMS];
    int num_items;
    int current_item;
};

void print_auction(struct Auction *auction) {
    printf("Current auction:\n");
    for (int i = 0; i < auction->num_items; i++) {
        printf("Item %d: %s\n", i + 1, auction->items[i].name);
        printf("Starting bid: %d\n", auction->items[i].starting_bid);
        printf("Current bid: %d\n", auction->items[i].current_bid);
        printf("Number of bids: %d\n", auction->items[i].num_bids);
        printf("Highest bidder: %s\n\n", auction->items[i].highest_bidder);
    }
}

void add_item(struct Auction *auction, char *name, int starting_bid) {
    if (auction->num_items >= MAX_ITEMS) {
        printf("Error: cannot add more items to the auction.\n");
        return;
    }

    strcpy(auction->items[auction->num_items].name, name);
    auction->items[auction->num_items].starting_bid = starting_bid;
    auction->items[auction->num_items].current_bid = starting_bid;
    auction->items[auction->num_items].num_bids = 0;
    strcpy(auction->items[auction->num_items].highest_bidder, "");

    auction->num_items++;
}

void place_bid(struct Auction *auction, int item_index, char *bidder_name, int bid) {
    if (item_index < 0 || item_index >= auction->num_items) {
        printf("Error: invalid item index.\n");
        return;
    }

    if (bid <= auction->items[item_index].current_bid) {
        printf("Error: bid must be higher than the current bid.\n");
        return;
    }

    auction->items[item_index].current_bid = bid;
    auction->items[item_index].num_bids++;
    strcpy(auction->items[item_index].highest_bidder, bidder_name);
}

void end_auction(struct Auction *auction) {
    for (int i = 0; i < auction->num_items; i++) {
        printf("Item %d: %s\n", i + 1, auction->items[i].name);
        printf("Winning bid: %d\n", auction->items[i].current_bid);
        printf("Winning bidder: %s\n\n", auction->items[i].highest_bidder);
    }
}

int main() {
    struct Auction auction;
    auction.num_items = 0;
    auction.current_item = 0;

    add_item(&auction, "Mona Lisa", 1000000);
    add_item(&auction, "Starry Night", 500000);
    add_item(&auction, "The Scream", 250000);

    print_auction(&auction);

    place_bid(&auction, 0, "John Smith", 1100000);
    place_bid(&auction, 1, "Mary Jones", 550000);
    place_bid(&auction, 2, "Bob Brown", 275000);

    print_auction(&auction);

    end_auction(&auction);

    return 0;
}