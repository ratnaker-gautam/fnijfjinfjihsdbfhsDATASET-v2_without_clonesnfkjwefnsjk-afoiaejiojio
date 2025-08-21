//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 1000

// Define the data structures for the item and bid
typedef struct {
    int id;
    char name[100];
    float reserve_price;
    float current_price;
    int highest_bidder_id;
} Item;

typedef struct {
    int id;
    int item_id;
    int bidder_id;
    float amount;
} Bid;

// Define the global variables
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(Item item) {
    items[num_items] = item;
    num_items++;
}

// Function to add a bid to the auction
void add_bid(Bid bid) {
    bids[num_bids] = bid;
    num_bids++;
}

// Function to find the highest bid for an item
float find_highest_bid(int item_id) {
    float highest_bid = 0;
    for (int i = 0; i < num_bids; i++) {
        if (bids[i].item_id == item_id && bids[i].amount > highest_bid) {
            highest_bid = bids[i].amount;
        }
    }
    return highest_bid;
}

// Function to find the highest bidder for an item
int find_highest_bidder(int item_id) {
    int highest_bidder_id = 0;
    float highest_bid = 0;
    for (int i = 0; i < num_bids; i++) {
        if (bids[i].item_id == item_id && bids[i].amount > highest_bid) {
            highest_bid = bids[i].amount;
            highest_bidder_id = bids[i].bidder_id;
        }
    }
    return highest_bidder_id;
}

// Function to close the auction
void close_auction() {
    for (int i = 0; i < num_items; i++) {
        float highest_bid = find_highest_bid(items[i].id);
        if (highest_bid >= items[i].reserve_price) {
            int highest_bidder_id = find_highest_bidder(items[i].id);
            printf("Item %d sold to bidder %d for $%.2f\n", items[i].id, highest_bidder_id, highest_bid);
        } else {
            printf("Item %d did not meet its reserve price\n", items[i].id);
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create some items
    Item item1 = {1, "Painting", 100.0, 0.0, 0};
    Item item2 = {2, "Sculpture", 200.0, 0.0, 0};
    Item item3 = {3, "Vase", 50.0, 0.0, 0};
    add_item(item1);
    add_item(item2);
    add_item(item3);

    // Create some bids
    Bid bid1 = {1, 1, 1, 110.0};
    Bid bid2 = {2, 2, 2, 210.0};
    Bid bid3 = {3, 3, 3, 60.0};
    add_bid(bid1);
    add_bid(bid2);
    add_bid(bid3);

    // Close the auction
    close_auction();

    return 0;
}