//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float starting_price;
    int duration; // in seconds
    time_t end_time;
} AuctionItem;

typedef struct {
    char bidder_name[NAME_LENGTH];
    float bid_amount;
} Bid;

typedef struct {
    AuctionItem item;
    Bid bids[MAX_BIDS];
    int bid_count;
} Auction;

void add_auction_item(Auction* auction, const char* name, float starting_price, int duration) {
    strncpy(auction->item.name, name, NAME_LENGTH);
    auction->item.starting_price = starting_price;
    auction->item.duration = duration;
    auction->item.end_time = time(NULL) + duration;
    auction->bid_count = 0;
}

void display_auction_item(Auction* auction) {
    printf("Auction Item: %s\n", auction->item.name);
    printf("Starting Price: $%.2f\n", auction->item.starting_price);
    printf("Auction Ends In: %ld seconds\n", auction->item.end_time - time(NULL));
    printf("Number of Bids: %d\n", auction->bid_count);
}

int place_bid(Auction* auction, const char* bidder_name, float bid_amount) {
    if (time(NULL) >= auction->item.end_time) {
        printf("Auction has already ended.\n");
        return -1;
    }
    if (bid_amount <= auction->item.starting_price) {
        printf("Bid must be higher than the starting price of $%.2f\n", auction->item.starting_price);
        return -1;
    }
    if (auction->bid_count >= MAX_BIDS) {
        printf("Maximum number of bids reached.\n");
        return -1;
    }
    
    Bid new_bid;
    strncpy(new_bid.bidder_name, bidder_name, NAME_LENGTH);
    new_bid.bid_amount = bid_amount;
    auction->bids[auction->bid_count++] = new_bid;

    printf("Bid placed: %s bid $%.2f on %s\n", new_bid.bidder_name, new_bid.bid_amount, auction->item.name);
    return 0;
}

void show_bids(Auction* auction) {
    printf("Bids for auction item %s:\n", auction->item.name);
    if (auction->bid_count == 0) {
        printf("No bids have been placed.\n");
    } else {
        for (int i = 0; i < auction->bid_count; i++) {
            printf("%s bid $%.2f\n", auction->bids[i].bidder_name, auction->bids[i].bid_amount);
        }
    }
}

void close_auction(Auction* auction) {
    if (time(NULL) < auction->item.end_time) {
        printf("Auction is still ongoing. You cannot close it yet.\n");
        return;
    }

    if (auction->bid_count == 0) {
        printf("No bids were placed. Auction %s has ended with no winner.\n", auction->item.name);
    } else {
        Bid winning_bid = auction->bids[0];
        for (int i = 1; i < auction->bid_count; i++) {
            if (auction->bids[i].bid_amount > winning_bid.bid_amount) {
                winning_bid = auction->bids[i];
            }
        }
        printf("Auction %s has ended. The winner is %s with a bid of $%.2f\n", 
               auction->item.name, winning_bid.bidder_name, winning_bid.bid_amount);
    }
}

int main() {
    Auction auction;
    add_auction_item(&auction, "Vintage Guitar", 200.0, 10); // Auction for 10 seconds
    
    display_auction_item(&auction);

    place_bid(&auction, "Alice", 250.0);
    place_bid(&auction, "Bob", 220.0);
    place_bid(&auction, "Charlie", 300.0);
    
    show_bids(&auction);

    // Wait for the auction to end
    while (time(NULL) < auction.item.end_time) {
        sleep(1); // Sleep to avoid busy-waiting
    }

    close_auction(&auction);

    return 0;
}