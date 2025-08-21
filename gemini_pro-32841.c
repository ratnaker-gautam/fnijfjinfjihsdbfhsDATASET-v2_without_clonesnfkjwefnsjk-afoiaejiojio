//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 100

// Define the structure of an item
typedef struct {
    int id;
    char name[50];
    float reserve_price;
    float current_bid;
    int num_bids;
} Item;

// Define the structure of a bid
typedef struct {
    int id;
    int item_id;
    float bid_amount;
} Bid;

// Define the global variables
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(int id, char *name, float reserve_price) {
    items[num_items].id = id;
    strcpy(items[num_items].name, name);
    items[num_items].reserve_price = reserve_price;
    items[num_items].current_bid = 0.0;
    items[num_items].num_bids = 0;
    num_items++;
}

// Function to add a bid to the auction
void add_bid(int id, int item_id, float bid_amount) {
    bids[num_bids].id = id;
    bids[num_bids].item_id = item_id;
    bids[num_bids].bid_amount = bid_amount;
    num_bids++;
    
    // Update the current bid for the item
    items[item_id - 1].current_bid = bid_amount;
    items[item_id - 1].num_bids++;
}

// Function to print the details of an item
void print_item(Item item) {
    printf("Item ID: %d\n", item.id);
    printf("Item Name: %s\n", item.name);
    printf("Reserve Price: %.2f\n", item.reserve_price);
    printf("Current Bid: %.2f\n", item.current_bid);
    printf("Number of Bids: %d\n", item.num_bids);
    printf("\n");
}

// Function to print the details of a bid
void print_bid(Bid bid) {
    printf("Bid ID: %d\n", bid.id);
    printf("Item ID: %d\n", bid.item_id);
    printf("Bid Amount: %.2f\n", bid.bid_amount);
    printf("\n");
}

// Function to print the details of all items
void print_all_items() {
    for (int i = 0; i < num_items; i++) {
        print_item(items[i]);
    }
}

// Function to print the details of all bids
void print_all_bids() {
    for (int i = 0; i < num_bids; i++) {
        print_bid(bids[i]);
    }
}

// Main function
int main() {
    // Add some items to the auction
    add_item(1, "Painting", 100.0);
    add_item(2, "Sculpture", 200.0);
    add_item(3, "Vase", 50.0);

    // Add some bids to the auction
    add_bid(1, 1, 110.0);
    add_bid(2, 2, 210.0);
    add_bid(3, 3, 60.0);

    // Print the details of all items
    printf("Items:\n");
    print_all_items();

    // Print the details of all bids
    printf("Bids:\n");
    print_all_bids();

    return 0;
}