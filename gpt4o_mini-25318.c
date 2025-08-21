//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BID_HISTORY 100

typedef struct {
    char item_name[50];
    char seller[50];
    float starting_bid;
    time_t auction_end_time;
    float current_bid;
    char highest_bidder[50];
    int bid_count;
} AuctionItem;

typedef struct {
    char bidder[50];
    float bid_amount;
} BidHistory;

typedef struct {
    AuctionItem items[MAX_ITEMS];
    BidHistory bid_history[MAX_ITEMS][MAX_BID_HISTORY];
    int item_count;
} AuctionSystem;

void initialize_auction(AuctionSystem *auction) {
    auction->item_count = 0;
}

void add_item(AuctionSystem *auction, const char *item_name, const char *seller, float starting_bid, int duration_minutes) {
    if (auction->item_count >= MAX_ITEMS) {
        printf("Maximum items reached!\n");
        return;
    }
    AuctionItem *item = &auction->items[auction->item_count];
    strncpy(item->item_name, item_name, sizeof(item->item_name));
    strncpy(item->seller, seller, sizeof(item->seller));
    item->starting_bid = starting_bid;
    item->auction_end_time = time(NULL) + (duration_minutes * 60);
    item->current_bid = starting_bid;
    strcpy(item->highest_bidder, "No bids yet");
    item->bid_count = 0;
    auction->item_count++;
    printf("Item '%s' added successfully!\n", item_name);
}

void display_items(AuctionSystem *auction) {
    printf("\n--- Current Auction Items ---\n");
    for (int i = 0; i < auction->item_count; i++) {
        AuctionItem *item = &auction->items[i];
        printf("Item %d: %s\n", i + 1, item->item_name);
        printf("Seller: %s\n", item->seller);
        printf("Current Bid: $%.2f\n", item->current_bid);
        printf("Highest Bidder: %s\n", item->highest_bidder);
        printf("Auction ends in: %ld seconds\n", item->auction_end_time - time(NULL));
        printf("-----------------------------\n");
    }
}

void place_bid(AuctionSystem *auction, int item_index, const char *bidder_name, float bid_amount) {
    if (item_index < 0 || item_index >= auction->item_count) {
        printf("Invalid item index!\n");
        return;
    }

    AuctionItem *item = &auction->items[item_index];

    if (time(NULL) > item->auction_end_time) {
        printf("Auction ended for item '%s'\n", item->item_name);
        return;
    }

    if (bid_amount <= item->current_bid) {
        printf("Bid must be higher than the current bid of $%.2f\n", item->current_bid);
        return;
    }

    item->current_bid = bid_amount;
    strncpy(item->highest_bidder, bidder_name, sizeof(item->highest_bidder));
    item->bid_count++;

    BidHistory *history = &auction->bid_history[item_index][item->bid_count - 1];
    strncpy(history->bidder, bidder_name, sizeof(history->bidder));
    history->bid_amount = bid_amount;

    printf("%s placed a bid of $%.2f for item '%s'\n", bidder_name, bid_amount, item->item_name);
}

void end_auction(AuctionSystem *auction, int item_index) {
    if (item_index < 0 || item_index >= auction->item_count) {
        printf("Invalid item index!\n");
        return;
    }

    AuctionItem *item = &auction->items[item_index];

    if (time(NULL) < item->auction_end_time) {
        printf("Auction for item '%s' is still ongoing\n", item->item_name);
        return;
    }

    printf("Auction for item '%s' has ended.\n", item->item_name);
    printf("Final Price: $%.2f\n", item->current_bid);
    printf("Sold to: %s\n", item->highest_bidder);
}

int main() {
    AuctionSystem auction;
    initialize_auction(&auction);

    add_item(&auction, "Vintage Clock", "Alice", 50.0, 2);
    add_item(&auction, "Antique Vase", "Bob", 75.0, 1);
    
    sleep(1); // Placeholder for time passage; replace with actual logic as needed

    display_items(&auction);

    place_bid(&auction, 0, "Charlie", 60.0);
    place_bid(&auction, 0, "Dave", 75.0);
    place_bid(&auction, 1, "Eve", 80.0);
    
    sleep(1); // Placeholder for time passage

    end_auction(&auction, 0);
    end_auction(&auction, 1);
    
    return 0;
}