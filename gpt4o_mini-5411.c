//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_USERS 10
#define MAX_LEN 50

typedef struct {
    char username[MAX_LEN];
    float bid_amount;
    time_t bid_time;
} Bid;

typedef struct {
    int auction_id;
    char item_description[MAX_LEN];
    float starting_price;
    Bid bids[MAX_BIDS];
    int bid_count;
    time_t auction_end;
} Auction;

int auction_count = 0;
Auction auctions[MAX_BIDS];

void initialize_auction(Auction *auction, int id, const char *description, float starting_price, int duration) {
    auction->auction_id = id;
    strncpy(auction->item_description, description, MAX_LEN);
    auction->starting_price = starting_price;
    auction->bid_count = 0;
    auction->auction_end = time(NULL) + duration;
}

void place_bid(Auction *auction, const char *username, float bid_amount) {
    if (auction->bid_count >= MAX_BIDS) {
        printf("Max bid limit reached for auction %d.\n", auction->auction_id);
        return;
    }

    if (bid_amount <= auction->starting_price) {
        printf("Bid amount must be higher than starting price of %.2f.\n", auction->starting_price);
        return;
    }

    Bid new_bid;
    strncpy(new_bid.username, username, MAX_LEN);
    new_bid.bid_amount = bid_amount;
    new_bid.bid_time = time(NULL);
    auction->bids[auction->bid_count++] = new_bid;
    
    auction->starting_price = bid_amount; // Updating starting price to the latest bid amount
    printf("Bid placed by %s: %.2f for auction %d.\n", username, bid_amount, auction->auction_id);
}

void display_auction(Auction *auction) {
    printf("\nAuction ID: %d\n", auction->auction_id);
    printf("Item: %s\n", auction->item_description);
    printf("Current Highest Bid: %.2f\n", auction->starting_price);
    printf("Auction ends in: %ld seconds\n\n", (long)(auction->auction_end - time(NULL)));
    
    printf("Bids:\n");
    for (int i = 0; i < auction->bid_count; i++) {
        printf("%s: %.2f at %s", auction->bids[i].username, auction->bids[i].bid_amount, ctime(&auction->bids[i].bid_time));
    }
}

void check_auction_status(Auction *auction) {
    if (time(NULL) > auction->auction_end) {
        printf("Auction %d has ended.\n", auction->auction_id);
        printf("Winning Bid: %.2f\n", auction->bids[auction->bid_count - 1].bid_amount);
    } else {
        printf("Auction %d is still active.\n", auction->auction_id);
    }
}

int main() {
    int duration = 60; // Duration of auction in seconds
    initialize_auction(&auctions[auction_count++], 1, "Cybernetic Eye Enhancer", 100.0, duration);
    initialize_auction(&auctions[auction_count++], 2, "Neural Interface", 150.0, duration);

    // Simulate Users placing bids
    place_bid(&auctions[0], "UserA_2087", 120.0);
    display_auction(&auctions[0]);

    sleep(10); // wait for 10 seconds
    place_bid(&auctions[0], "UserB_2121", 125.5);
    display_auction(&auctions[0]);

    sleep(10); // wait for another 10 seconds
    place_bid(&auctions[1], "UserC_2222", 180.0);
    display_auction(&auctions[1]);

    // Simulate waiting for auction to end
    sleep(50); // wait for the auction to end
    check_auction_status(&auctions[0]);
    check_auction_status(&auctions[1]);
    
    return 0;
}