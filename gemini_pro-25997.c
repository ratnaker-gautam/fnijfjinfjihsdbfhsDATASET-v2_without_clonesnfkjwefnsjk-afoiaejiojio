//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    int item_id;
    char item_name[50];
    float reserve_price;
    float current_bid;
    int num_bids;
    int winning_bidder_id;
} item_t;

typedef struct {
    int bidder_id;
    char bidder_name[50];
    float balance;
} bidder_t;

// Initialize the auction system
void init_auction(item_t items[], bidder_t bidders[], int num_items, int num_bidders) {
    // Initialize items
    for (int i = 0; i < num_items; i++) {
        items[i].item_id = i;
        sprintf(items[i].item_name, "Item %d", i);
        items[i].reserve_price = (rand() % 1000) / 100.0;
        items[i].current_bid = 0.0;
        items[i].num_bids = 0;
        items[i].winning_bidder_id = -1;
    }

    // Initialize bidders
    for (int i = 0; i < num_bidders; i++) {
        bidders[i].bidder_id = i;
        sprintf(bidders[i].bidder_name, "Bidder %d", i);
        bidders[i].balance = (rand() % 1000) / 100.0;
    }
}

// Place a bid on an item
void place_bid(item_t items[], bidder_t bidders[], int item_id, int bidder_id, float bid_amount) {
    // Check if the bid is valid
    if (bid_amount <= items[item_id].current_bid || bid_amount < items[item_id].reserve_price || bidders[bidder_id].balance < bid_amount) {
        printf("Invalid bid. The bid must be higher than the current bid, the reserve price, and the bidder's balance.\n");
        return;
    }

    // Update the item's current bid and winning bidder
    items[item_id].current_bid = bid_amount;
    items[item_id].winning_bidder_id = bidder_id;

    // Update the bidder's balance
    bidders[bidder_id].balance -= bid_amount;

    // Increment the number of bids on the item
    items[item_id].num_bids++;
}

// End the auction and determine the winners
void end_auction(item_t items[], bidder_t bidders[], int num_items, int num_bidders) {
    // Print the winning bids for each item
    for (int i = 0; i < num_items; i++) {
        if (items[i].winning_bidder_id != -1) {
            printf("Item %d: Winning bid: $%.2f by %s\n", items[i].item_id, items[i].current_bid, bidders[items[i].winning_bidder_id].bidder_name);
        } else {
            printf("Item %d: No bids received.\n", items[i].item_id);
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the auction system
    item_t items[MAX_ITEMS];
    bidder_t bidders[MAX_BIDS];
    int num_items = 10;
    int num_bidders = 5;
    init_auction(items, bidders, num_items, num_bidders);

    // Place some bids
    place_bid(items, bidders, 0, 1, 100.0);
    place_bid(items, bidders, 1, 2, 150.0);
    place_bid(items, bidders, 2, 3, 200.0);
    place_bid(items, bidders, 3, 4, 250.0);
    place_bid(items, bidders, 4, 0, 300.0);

    // End the auction
    end_auction(items, bidders, num_items, num_bidders);

    return 0;
}