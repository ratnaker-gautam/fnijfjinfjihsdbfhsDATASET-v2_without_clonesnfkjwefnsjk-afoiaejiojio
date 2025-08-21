//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defines the maximum number of bids
#define MAX_BIDS 10

// Defines the maximum number of items
#define MAX_ITEMS 5

// Defines the maximum bid amount
#define MAX_BID 10000

// Structure to represent a bid
typedef struct {
    int bidder_id;
    int item_id;
    int bid_amount;
} Bid;

// Structure to represent an item
typedef struct {
    int item_id;
    char *item_name;
    int reserve_price;
    int highest_bid;
    int winning_bidder_id;
} Item;

// Function to generate a random bid
Bid generate_bid(int bidder_id, int item_id) {
    // Generates a random bid amount
    int bid_amount = rand() % MAX_BID + 1;

    // Creates a new bid
    Bid bid = {bidder_id, item_id, bid_amount};

    // Returns the new bid
    return bid;
}

// Function to process a bid
void process_bid(Bid bid, Item *item) {
    // Checks if the bid is higher than the current highest bid
    if (bid.bid_amount > item->highest_bid) {
        // Updates the highest bid
        item->highest_bid = bid.bid_amount;

        // Updates the winning bidder ID
        item->winning_bidder_id = bid.bidder_id;
    }
}

// Function to run the auction
void run_auction(Item *items, int num_items) {
    // Generates a random number of bids
    int num_bids = rand() % MAX_BIDS + 1;

    // Creates an array of bids
    Bid bids[num_bids];

    // Generates random bids
    for (int i = 0; i < num_bids; i++) {
        // Generates a random bidder ID
        int bidder_id = rand() % num_items + 1;

        // Generates a random item ID
        int item_id = rand() % num_items + 1;

        // Generates a random bid
        Bid bid = generate_bid(bidder_id, item_id);

        // Adds the bid to the array of bids
        bids[i] = bid;
    }

    // Processes the bids
    for (int i = 0; i < num_bids; i++) {
        // Gets the current item
        Item *item = &items[bids[i].item_id - 1];

        // Processes the bid
        process_bid(bids[i], item);
    }

    // Prints the results of the auction
    for (int i = 0; i < num_items; i++) {
        // Gets the current item
        Item item = items[i];

        // Prints the item name
        printf("Item: %s\n", item.item_name);

        // Prints the reserve price
        printf("Reserve Price: %d\n", item.reserve_price);

        // Prints the highest bid
        printf("Highest Bid: %d\n", item.highest_bid);

        // Prints the winning bidder ID
        printf("Winning Bidder ID: %d\n\n", item.winning_bidder_id);
    }
}

// Main function
int main() {
    // Sets the random seed
    srand(time(NULL));

    // Creates an array of items
    Item items[MAX_ITEMS] = {
        {1, "iPhone 13 Pro Max", 1000, 0, 0},
        {2, "MacBook Pro 14-inch", 2000, 0, 0},
        {3, "AirPods Pro", 200, 0, 0},
        {4, "Apple Watch Series 7", 400, 0, 0},
        {5, "iPad Pro 12.9-inch", 1500, 0, 0}
    };

    // Runs the auction
    run_auction(items, MAX_ITEMS);

    return 0;
}