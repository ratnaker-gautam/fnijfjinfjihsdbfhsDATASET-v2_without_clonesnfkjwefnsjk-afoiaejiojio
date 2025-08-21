//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_AUCTIONS 10
#define MAX_BIDders 5

typedef struct Auction {
    char name[50];
    int starting_price;
    int reserve_price;
    int current_bid;
    struct Bidder *bidders;
} Auction;

typedef struct Bidder {
    char name[50];
    int bid;
    struct Bidder *next;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDders];

void initialize_auctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        auctions[i].name[0] = '\0';
        auctions[i].starting_price = 0;
        auctions[i].reserve_price = 0;
        auctions[i].current_bid = 0;
        auctions[i].bidders = NULL;
    }
}

void initialize_bidders() {
    for (int i = 0; i < MAX_BIDders; i++) {
        bidders[i].name[0] = '\0';
        bidders[i].bid = 0;
        bidders[i].next = NULL;
    }
}

void add_auction(char *name, int starting_price, int reserve_price) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (auctions[i].name[0] == '\0') {
            strcpy(auctions[i].name, name);
            auctions[i].starting_price = starting_price;
            auctions[i].reserve_price = reserve_price;
            auctions[i].current_bid = 0;
            auctions[i].bidders = NULL;
            return;
        }
    }

    printf("Error: No more auctions available.\n");
}

void add_bidder(char *name, int bid) {
    for (int i = 0; i < MAX_BIDders; i++) {
        if (bidders[i].name[0] == '\0') {
            strcpy(bidders[i].name, name);
            bidders[i].bid = bid;
            bidders[i].next = NULL;
            return;
        }
    }

    printf("Error: No more bidders available.\n");
}

void start_auction(Auction *auction) {
    printf("Auction: %s\n", auction->name);
    printf("Starting price: $%d\n", auction->starting_price);
    printf("Reserve price: $%d\n", auction->reserve_price);

    Bidder *highest_bidder = NULL;
    for (Bidder *bidder = auction->bidders; bidder; bidder = bidder->next) {
        printf("Bidder: %s, Bid: $%d\n", bidder->name, bidder->bid);
        if (highest_bidder == NULL || bidder->bid > highest_bidder->bid) {
            highest_bidder = bidder;
        }
    }

    if (highest_bidder) {
        printf("Winner: %s, Bid: $%d\n", highest_bidder->name, highest_bidder->bid);
    } else {
        printf("No bids received.\n");
    }
}

int main() {
    initialize_auctions();
    initialize_bidders();

    add_auction("Painting", 100, 80);
    add_auction("Sculpture", 150, 120);
    add_bidder("John Doe", 120);
    add_bidder("Jane Doe", 130);
    add_bidder("Bill Smith", 140);

    start_auction(&auctions[0]);
    start_auction(&auctions[1]);

    return 0;
}