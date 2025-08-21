//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the auction
#define MAX_ITEMS 100

// Define the maximum length of an item name
#define MAX_NAME_LENGTH 50

// Define the maximum number of bids per item
#define MAX_BIDS_PER_ITEM 10

// Define the structure of an item
typedef struct {
    char name[MAX_NAME_LENGTH];
    float starting_price;
    float current_price;
    int num_bids;
    char bidders[MAX_BIDS_PER_ITEM][MAX_NAME_LENGTH];
    float bids[MAX_BIDS_PER_ITEM];
} Item;

// Define the structure of the auction
typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    int current_item;
} Auction;

// Function to initialize the auction
void init_auction(Auction *auction) {
    auction->num_items = 0;
    auction->current_item = -1;
}

// Function to add an item to the auction
void add_item(Auction *auction, char *name, float starting_price) {
    if (auction->num_items >= MAX_ITEMS) {
        printf("Error: maximum number of items reached\n");
        return;
    }

    strcpy(auction->items[auction->num_items].name, name);
    auction->items[auction->num_items].starting_price = starting_price;
    auction->items[auction->num_items].current_price = starting_price;
    auction->items[auction->num_items].num_bids = 0;
    auction->num_items++;
}

// Function to start the auction
void start_auction(Auction *auction) {
    if (auction->num_items == 0) {
        printf("Error: no items in auction\n");
        return;
    }

    auction->current_item++;
}

// Function to place a bid
void place_bid(Auction *auction, char *bidder, float bid) {
    if (auction->current_item == -1) {
        printf("Error: auction not started\n");
        return;
    }

    if (bid <= auction->items[auction->current_item].current_price) {
        printf("Error: bid must be higher than current price\n");
        return;
    }

    strcpy(auction->items[auction->current_item].bidders[auction->items[auction->current_item].num_bids], bidder);
    auction->items[auction->current_item].bids[auction->items[auction->current_item].num_bids] = bid;
    auction->items[auction->current_item].num_bids++;
    auction->items[auction->current_item].current_price = bid;
}

// Function to end the auction
void end_auction(Auction *auction) {
    if (auction->current_item == -1) {
        printf("Error: auction not started\n");
        return;
    }

    printf("Item %s sold to %s for $%.2f\n", auction->items[auction->current_item].name, auction->items[auction->current_item].bidders[auction->items[auction->current_item].num_bids - 1], auction->items[auction->current_item].current_price);
    auction->current_item++;
}

// Function to print the auction status
void print_auction_status(Auction *auction) {
    if (auction->current_item == -1) {
        printf("Auction not started\n");
    } else {
        printf("Current item: %s\n", auction->items[auction->current_item].name);
        printf("Current price: $%.2f\n", auction->items[auction->current_item].current_price);
        printf("Number of bids: %d\n", auction->items[auction->current_item].num_bids);
        for (int i = 0; i < auction->items[auction->current_item].num_bids; i++) {
            printf("Bidder %s: $%.2f\n", auction->items[auction->current_item].bidders[i], auction->items[auction->current_item].bids[i]);
        }
    }
}

// Main function
int main() {
    // Initialize the auction
    Auction auction;
    init_auction(&auction);

    // Add some items to the auction
    add_item(&auction, "Painting", 100.0);
    add_item(&auction, "Sculpture", 200.0);
    add_item(&auction, "Vase", 50.0);

    // Start the auction
    start_auction(&auction);

    // Place some bids
    place_bid(&auction, "John", 120.0);
    place_bid(&auction, "Mary", 150.0);
    place_bid(&auction, "Bob", 175.0);

    // End the auction
    end_auction(&auction);

    // Print the auction status
    print_auction_status(&auction);

    return 0;
}