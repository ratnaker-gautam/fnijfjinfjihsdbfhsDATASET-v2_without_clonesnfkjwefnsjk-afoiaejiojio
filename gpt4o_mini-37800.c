//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 5

typedef struct {
    char name[50];
    float bid_amount;
} Bidder;

typedef struct {
    char item_name[50];
    float starting_price;
    Bidder highest_bidder;
    int bid_count;
} AuctionItem;

void initialize_auction_items(AuctionItem *items) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        sprintf(items[i].item_name, "Item %d", i + 1);
        items[i].starting_price = (i + 1) * 10.0; // Starting price of $10, $20, ...
        items[i].highest_bidder.bid_amount = items[i].starting_price;
        strcpy(items[i].highest_bidder.name, "No bids yet");
        items[i].bid_count = 0;
    }
}

void place_bid(AuctionItem *item, const char *bidder_name, float amount) {
    if (amount > item->highest_bidder.bid_amount) {
        item->highest_bidder.bid_amount = amount;
        strcpy(item->highest_bidder.name, bidder_name);
        item->bid_count++;
        printf("Bid placed: %s bids $%.2f on %s\n", bidder_name, amount, item->item_name);
    } else {
        printf("Bid rejected: %s's bid of $%.2f is less than or equal to the current highest bid of $%.2f\n",
               bidder_name, amount, item->highest_bidder.bid_amount);
    }
}

void display_auction_items(AuctionItem *items) {
    printf("\nCurrent Auction Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item: %s, Starting Price: $%.2f, Highest Bid: %s ($%.2f), Total Bids: %d\n",
               items[i].item_name, items[i].starting_price,
               strcmp(items[i].highest_bidder.name, "No bids yet") == 0 ? "No bids yet" : items[i].highest_bidder.name,
               items[i].highest_bidder.bid_amount, items[i].bid_count);
    }
}

void auction_scenario(AuctionItem *items) {
    char *bidders[MAX_BIDDERS] = { "Alice", "Bob", "Charlie", "Diana", "Evan" };
    float bids[MAX_BIDDERS][MAX_ITEMS] = {
        { 15.0, 20.0, 30.0, 5.0, 12.0, 0, 0, 0, 0, 0 },
        { 22.0, 18.0, 12.0, 13.0, 25.0, 0, 0, 0, 0, 0 },
        { 30.0, 35.0, 40.0, 15.0, 10.0, 0, 0, 0, 0, 0 },
        { 28.0, 25.0, 11.0, 9.0, 14.0, 0, 0, 0, 0, 0 },
        { 32.0, 37.0, 45.0, 15.0, 12.0, 0, 0, 0, 0, 0 }
    };

    for (int i = 0; i < MAX_BIDDERS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (bids[i][j] > 0) {
                place_bid(&items[j], bidders[i], bids[i][j]);
            }
        }
    }
}

int main() {
    AuctionItem items[MAX_ITEMS];
    initialize_auction_items(items);
    auction_scenario(items);
    display_auction_items(items);
    
    return 0;
}