//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 1000

// Define the structure of an item
typedef struct {
    int id;
    char name[50];
    char description[200];
    float starting_price;
    float current_price;
    int highest_bidder_id;
} Item;

// Define the structure of a bid
typedef struct {
    int id;
    int item_id;
    int bidder_id;
    float amount;
    time_t timestamp;
} Bid;

// Initialize the items and bids arrays
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

// Initialize the number of items and bids
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(char *name, char *description, float starting_price) {
    // Create a new item
    Item item;
    item.id = num_items + 1;
    strcpy(item.name, name);
    strcpy(item.description, description);
    item.starting_price = starting_price;
    item.current_price = starting_price;
    item.highest_bidder_id = 0;

    // Add the item to the array of items
    items[num_items] = item;

    // Increment the number of items
    num_items++;
}

// Function to add a bid to the auction
void add_bid(int item_id, int bidder_id, float amount) {
    // Create a new bid
    Bid bid;
    bid.id = num_bids + 1;
    bid.item_id = item_id;
    bid.bidder_id = bidder_id;
    bid.amount = amount;
    bid.timestamp = time(NULL);

    // Add the bid to the array of bids
    bids[num_bids] = bid;

    // Increment the number of bids
    num_bids++;

    // Update the current price of the item
    Item *item = &items[item_id - 1];
    item->current_price = amount;

    // Update the highest bidder id of the item
    item->highest_bidder_id = bidder_id;
}

// Function to print the list of items
void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        Item item = items[i];
        printf("%d. %s (%.2f)\n", item.id, item.name, item.current_price);
    }
}

// Function to print the list of bids
void print_bids() {
    printf("Bids:\n");
    for (int i = 0; i < num_bids; i++) {
        Bid bid = bids[i];
        printf("%d. Item %d: %s (%.2f)\n", bid.id, bid.item_id, bid.bidder_id, bid.amount);
    }
}

// Main function
int main() {
    // Add some items to the auction
    add_item("iPhone 13 Pro", "The latest iPhone with all the bells and whistles", 999.00);
    add_item("MacBook Air", "The thinnest and lightest MacBook ever", 999.00);
    add_item("Apple Watch Series 7", "The most advanced Apple Watch yet", 399.00);

    // Add some bids to the auction
    add_bid(1, 1, 1000.00);
    add_bid(2, 2, 1050.00);
    add_bid(3, 3, 400.00);

    // Print the list of items
    print_items();

    // Print the list of bids
    print_bids();

    return 0;
}