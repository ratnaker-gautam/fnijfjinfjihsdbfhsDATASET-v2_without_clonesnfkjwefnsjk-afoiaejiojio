//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 1000

// Define the item structure
typedef struct {
    int id;
    char name[100];
    float starting_price;
    float current_price;
    int num_bids;
} Item;

// Define the bid structure
typedef struct {
    int id;
    int item_id;
    float amount;
} Bid;

// Declare the global variables
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(char *name, float starting_price) {
    // Check if the maximum number of items has been reached
    if (num_items >= MAX_ITEMS) {
        printf("Error: The maximum number of items has been reached.\n");
        return;
    }

    // Create a new item
    Item item;
    item.id = num_items + 1;
    strcpy(item.name, name);
    item.starting_price = starting_price;
    item.current_price = starting_price;
    item.num_bids = 0;

    // Add the item to the array of items
    items[num_items++] = item;
}

// Function to add a bid to the auction
void add_bid(int item_id, float amount) {
    // Check if the maximum number of bids has been reached
    if (num_bids >= MAX_BIDS) {
        printf("Error: The maximum number of bids has been reached.\n");
        return;
    }

    // Check if the item ID is valid
    if (item_id <= 0 || item_id > num_items) {
        printf("Error: Invalid item ID.\n");
        return;
    }

    // Check if the bid amount is greater than the current price
    if (amount <= items[item_id - 1].current_price) {
        printf("Error: Bid amount must be greater than the current price.\n");
        return;
    }

    // Create a new bid
    Bid bid;
    bid.id = num_bids + 1;
    bid.item_id = item_id;
    bid.amount = amount;

    // Add the bid to the array of bids
    bids[num_bids++] = bid;

    // Update the current price of the item
    items[item_id - 1].current_price = amount;
    items[item_id - 1].num_bids++;
}

// Function to print the auction results
void print_results() {
    // Print the header
    printf("Auction Results\n");
    printf("--------------------\n");

    // Print the items and their highest bids
    for (int i = 0; i < num_items; i++) {
        printf("Item: %s\n", items[i].name);
        printf("Starting Price: $%.2f\n", items[i].starting_price);
        printf("Highest Bid: $%.2f\n", items[i].current_price);
        printf("Number of Bids: %d\n\n", items[i].num_bids);
    }
}

// Main function
int main() {
    // Add some sample items to the auction
    add_item("Painting", 100.00);
    add_item("Sculpture", 200.00);
    add_item("Vase", 300.00);

    // Add some sample bids to the auction
    add_bid(1, 110.00);
    add_bid(2, 210.00);
    add_bid(3, 310.00);
    add_bid(1, 120.00);
    add_bid(2, 220.00);

    // Print the auction results
    print_results();

    return 0;
}