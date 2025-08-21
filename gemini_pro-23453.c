//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of bidders and items
#define MAX_BIDDERS 10
#define MAX_ITEMS 10

// Define the structure of a bidder
typedef struct {
    int id;
    char name[50];
    int balance;
} bidder;

// Define the structure of an item
typedef struct {
    int id;
    char name[50];
    int reserve_price;
    int current_bid;
    int winning_bidder_id;
} item;

// Define the structure of the auction system
typedef struct {
    bidder bidders[MAX_BIDDERS];
    int num_bidders;
    item items[MAX_ITEMS];
    int num_items;
} auction_system;

// Function to initialize the auction system
void initialize_auction_system(auction_system *system) {
    // Initialize the bidders
    system->num_bidders = 0;
    for (int i = 0; i < MAX_BIDDERS; i++) {
        system->bidders[i].id = i;
        strcpy(system->bidders[i].name, "Bidder");
        system->bidders[i].balance = 1000;
    }

    // Initialize the items
    system->num_items = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        system->items[i].id = i;
        strcpy(system->items[i].name, "Item");
        system->items[i].reserve_price = 100;
        system->items[i].current_bid = 0;
        system->items[i].winning_bidder_id = -1;
    }
}

// Function to add a bidder to the auction system
void add_bidder(auction_system *system, char *name) {
    if (system->num_bidders < MAX_BIDDERS) {
        strcpy(system->bidders[system->num_bidders].name, name);
        system->num_bidders++;
    } else {
        printf("Error: Maximum number of bidders reached.\n");
    }
}

// Function to add an item to the auction system
void add_item(auction_system *system, char *name, int reserve_price) {
    if (system->num_items < MAX_ITEMS) {
        strcpy(system->items[system->num_items].name, name);
        system->items[system->num_items].reserve_price = reserve_price;
        system->num_items++;
    } else {
        printf("Error: Maximum number of items reached.\n");
    }
}

// Function to place a bid on an item
void place_bid(auction_system *system, int bidder_id, int item_id, int bid) {
    // Check if the bidder is valid
    if (bidder_id < 0 || bidder_id >= system->num_bidders) {
        printf("Error: Invalid bidder ID.\n");
        return;
    }

    // Check if the item is valid
    if (item_id < 0 || item_id >= system->num_items) {
        printf("Error: Invalid item ID.\n");
        return;
    }

    // Check if the bid is valid
    if (bid < system->items[item_id].current_bid) {
        printf("Error: Bid must be higher than the current bid.\n");
        return;
    }

    // Check if the bidder has enough balance
    if (bid > system->bidders[bidder_id].balance) {
        printf("Error: Bidder does not have enough balance.\n");
        return;
    }

    // Place the bid
    system->items[item_id].current_bid = bid;
    system->items[item_id].winning_bidder_id = bidder_id;

    // Deduct the bid from the bidder's balance
    system->bidders[bidder_id].balance -= bid;
}

// Function to end the auction
void end_auction(auction_system *system) {
    // Iterate through the items and print the winning bids
    for (int i = 0; i < system->num_items; i++) {
        if (system->items[i].current_bid >= system->items[i].reserve_price) {
            printf("Item %d: %s - Winning bid: %d by bidder %d (%s)\n",
                system->items[i].id,
                system->items[i].name,
                system->items[i].current_bid,
                system->items[i].winning_bidder_id,
                system->bidders[system->items[i].winning_bidder_id].name);
        } else {
            printf("Item %d: %s - Reserve price not met\n",
                system->items[i].id,
                system->items[i].name);
        }
    }
}

// Main function
int main() {
    // Create the auction system
    auction_system system;
    initialize_auction_system(&system);

    // Add some bidders
    add_bidder(&system, "Alice");
    add_bidder(&system, "Bob");
    add_bidder(&system, "Carol");

    // Add some items
    add_item(&system, "Painting", 500);
    add_item(&system, "Sculpture", 1000);
    add_item(&system, "Vase", 200);

    // Place some bids
    place_bid(&system, 0, 0, 300);
    place_bid(&system, 1, 0, 400);
    place_bid(&system, 2, 1, 1200);
    place_bid(&system, 0, 2, 150);

    // End the auction
    end_auction(&system);

    return 0;
}