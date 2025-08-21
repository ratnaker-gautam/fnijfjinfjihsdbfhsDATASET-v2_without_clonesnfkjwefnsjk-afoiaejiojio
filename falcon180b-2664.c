//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for item
typedef struct {
    char name[100];
    int starting_bid;
    int current_bid;
    int highest_bidder;
} item;

// Function to compare two items based on their current bids
int compare_items(const void *a, const void *b) {
    const item *item_a = a;
    const item *item_b = b;
    
    if (item_a->current_bid > item_b->current_bid) {
        return -1;
    } else if (item_a->current_bid < item_b->current_bid) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the details of an item
void print_item(const item *item) {
    printf("Name: %s\n", item->name);
    printf("Starting Bid: $%d\n", item->starting_bid);
    printf("Current Bid: $%d\n", item->current_bid);
    printf("Highest Bidder: %d\n\n", item->highest_bidder);
}

// Function to update the current bid of an item
void update_current_bid(item *item, int new_bid) {
    item->current_bid = new_bid;
}

// Function to place a bid on an item
void place_bid(item *item, int bidder_id, int bid_amount) {
    if (bid_amount > item->current_bid) {
        update_current_bid(item, bid_amount);
        item->highest_bidder = bidder_id;
    }
}

// Main function
int main() {
    // Initialize items
    item items[3] = {
        {"Laptop", 500, 0, 0},
        {"Smartphone", 300, 0, 0},
        {"Tablet", 400, 0, 0}
    };
    
    // Initialize bidders
    int bidders[3] = {1, 2, 3};
    
    // Place bids
    place_bid(&items[0], 1, 550);
    place_bid(&items[1], 2, 350);
    place_bid(&items[2], 3, 450);
    
    // Print items in order of highest bid
    qsort(items, 3, sizeof(item), compare_items);
    
    for (int i = 0; i < 3; i++) {
        print_item(&items[i]);
    }
    
    return 0;
}