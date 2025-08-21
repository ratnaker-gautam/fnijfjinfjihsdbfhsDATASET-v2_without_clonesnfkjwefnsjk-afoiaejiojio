//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bidders and items
#define MAX_BIDDERS 10
#define MAX_ITEMS 10

// Define the structure of a bid
typedef struct {
    int bidder_id;
    int item_id;
    int bid_amount;
} Bid;

// Define the structure of an item
typedef struct {
    int item_id;
    int reserve_price;
    int highest_bid;
    int winning_bidder;
} Item;

// Define the structure of a bidder
typedef struct {
    int bidder_id;
    int budget;
    int num_bids;
    Bid* bids;
} Bidder;

// Function to generate a random number between min and max
int random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize the bidders
void initialize_bidders(Bidder* bidders, int num_bidders) {
    for (int i = 0; i < num_bidders; i++) {
        bidders[i].bidder_id = i;
        bidders[i].budget = random_int(100, 1000);
        bidders[i].num_bids = 0;
        bidders[i].bids = NULL;
    }
}

// Function to initialize the items
void initialize_items(Item* items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        items[i].item_id = i;
        items[i].reserve_price = random_int(100, 500);
        items[i].highest_bid = 0;
        items[i].winning_bidder = -1;
    }
}

// Function to place a bid
void place_bid(Bidder* bidder, Item* item, int bid_amount) {
    // Check if the bid is valid
    if (bid_amount > bidder->budget || bid_amount < item->reserve_price) {
        return;
    }

    // Create a new bid
    Bid* bid = malloc(sizeof(Bid));
    bid->bidder_id = bidder->bidder_id;
    bid->item_id = item->item_id;
    bid->bid_amount = bid_amount;

    // Add the bid to the bidder's list of bids
    bidder->bids = realloc(bidder->bids, (bidder->num_bids + 1) * sizeof(Bid));
    bidder->bids[bidder->num_bids] = *bid;
    bidder->num_bids++;

    // Update the item's highest bid
    if (bid_amount > item->highest_bid) {
        item->highest_bid = bid_amount;
        item->winning_bidder = bidder->bidder_id;
    }
}

// Function to run the auction
void run_auction(Bidder* bidders, Item* items, int num_bidders, int num_items) {
    // Run the auction for a fixed number of rounds
    for (int round = 0; round < 10; round++) {
        // Each bidder places a bid on a random item
        for (int i = 0; i < num_bidders; i++) {
            int item_id = random_int(0, num_items - 1);
            int bid_amount = random_int(bidders[i].budget / 2, bidders[i].budget);
            place_bid(&bidders[i], &items[item_id], bid_amount);
        }
    }
}

// Function to print the results of the auction
void print_results(Bidder* bidders, Item* items, int num_bidders, int num_items) {
    // Print the winning bidders for each item
    for (int i = 0; i < num_items; i++) {
        printf("Item %d: ", items[i].item_id);
        if (items[i].winning_bidder != -1) {
            printf("won by bidder %d for $%d\n", items[i].winning_bidder, items[i].highest_bid);
        } else {
            printf("not sold\n");
        }
    }

    // Print the average number of bids per bidder
    int total_bids = 0;
    for (int i = 0; i < num_bidders; i++) {
        total_bids += bidders[i].num_bids;
    }
    printf("Average number of bids per bidder: %.2f\n", (float)total_bids / num_bidders);

    // Print the average winning bid price
    int total_winning_bids = 0;
    for (int i = 0; i < num_items; i++) {
        if (items[i].winning_bidder != -1) {
            total_winning_bids += items[i].highest_bid;
        }
    }
    printf("Average winning bid price: %.2f\n", (float)total_winning_bids / num_items);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bidders and items
    Bidder bidders[MAX_BIDDERS];
    Item items[MAX_ITEMS];

    // Initialize the bidders and items
    initialize_bidders(bidders, MAX_BIDDERS);
    initialize_items(items, MAX_ITEMS);

    // Run the auction
    run_auction(bidders, items, MAX_BIDDERS, MAX_ITEMS);

    // Print the results of the auction
    print_results(bidders, items, MAX_BIDDERS, MAX_ITEMS);

    return 0;
}