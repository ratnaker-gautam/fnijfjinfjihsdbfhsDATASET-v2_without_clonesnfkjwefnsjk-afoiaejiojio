//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDDERS 100
#define MAX_BIDS 1000
#define MAX_PRICE 10000

typedef struct bidder {
    int id;
    char name[100];
    int bids[MAX_BIDS];
    int bid_count;
    int highest_bid;
} bidder;

typedef struct auction {
    bidder bidders[MAX_BIDDERS];
    int num_bidders;
    int bid_count;
    int highest_bid;
    char item_name[100];
    int price;
} auction;

void add_bidder(auction* auction, char* name) {
    if (auction->num_bidders < MAX_BIDDERS) {
        int new_id = auction->num_bidders;
        strcpy(auction->bidders[new_id].name, name);
        auction->bidders[new_id].bid_count = 0;
        auction->bidders[new_id].highest_bid = 0;
        auction->num_bidders++;
    } else {
        printf("Too many bidders!\n");
    }
}

void bid(auction* auction, int bidder_id, int price) {
    if (auction->bid_count < MAX_BIDS && price <= auction->price) {
        auction->bidders[bidder_id].bids[auction->bid_count] = price;
        auction->bid_count++;
        if (price > auction->highest_bid) {
            auction->highest_bid = price;
        }
    } else {
        printf("Invalid bid!\n");
    }
}

void print_auction(auction* auction) {
    printf("Auctions\n");
    printf("-----------------------------------------\n");
    printf("Item name: %s\n", auction->item_name);
    printf("Price: %d\n", auction->price);
    printf("Bidders:\n");
    for (int i = 0; i < auction->num_bidders; i++) {
        printf("  Bidder %d: %s\n", i, auction->bidders[i].name);
        for (int j = 0; j < auction->bid_count; j++) {
            printf("    Bid %d: %d\n", j, auction->bidders[i].bids[j]);
        }
    }
    printf("Highest bid: %d\n", auction->highest_bid);
    printf("-----------------------------------------\n");
}

int main() {
    auction auction_1;
    add_bidder(&auction_1, "John");
    bid(&auction_1, 1, 100);
    bid(&auction_1, 2, 200);
    bid(&auction_1, 1, 300);
    print_auction(&auction_1);
    return 0;
}