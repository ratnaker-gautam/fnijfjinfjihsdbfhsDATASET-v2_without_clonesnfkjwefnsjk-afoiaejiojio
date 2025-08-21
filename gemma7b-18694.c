//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 10
#define MAX_BIDDERS 20

typedef struct Auction {
    char name[20];
    int starting_price;
    int reserve_price;
    int current_bid;
    struct Bidder *bidders;
} Auction;

typedef struct Bidder {
    char name[20];
    int bid;
    struct Bidder *next;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDDERS];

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
    for (int i = 0; i < MAX_BIDDERS; i++) {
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

    printf("Error: No more auctions can be added.\n");
}

void add_bidder(char *name, int bid) {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        if (bidders[i].name[0] == '\0') {
            strcpy(bidders[i].name, name);
            bidders[i].bid = bid;
            bidders[i].next = NULL;
            return;
        }
    }

    printf("Error: No more bidders can be added.\n");
}

void start_auction(Auction *auction) {
    int highest_bid = 0;

    for (Bidder *bidder = auction->bidders; bidder; bidder = bidder->next) {
        if (bidder->bid > highest_bid) {
            highest_bid = bidder->bid;
        }
    }

    if (highest_bid >= auction->reserve_price) {
        printf("Congratulations, %s, you won the auction for %s at %d.\n", bidders[0].name, auction->name, highest_bid);
    } else {
        printf("No bids met the reserve price for %s.\n", auction->name);
    }
}

int main() {
    initialize_auctions();
    initialize_bidders();

    add_auction("Painting", 100, 80);
    add_auction("Sculpture", 200, 160);
    add_bidder("John Doe", 120);
    add_bidder("Jane Doe", 140);

    start_auction(&auctions[0]);
    start_auction(&auctions[1]);

    return 0;
}