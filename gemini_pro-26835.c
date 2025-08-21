//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 1000

// Define the structure of an item
typedef struct Item {
  int id;
  char *name;
  float reserve_price;
  float current_bid;
  int num_bids;
} Item;

// Define the structure of a bid
typedef struct Bid {
  int item_id;
  char *bidder_name;
  float bid_amount;
} Bid;

// Create an array of items
Item items[MAX_ITEMS];

// Create an array of bids
Bid bids[MAX_BIDS];

// Initialize the auction system
void init_auction_system() {
  // Initialize the items
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i].id = 0;
    items[i].name = NULL;
    items[i].reserve_price = 0.0;
    items[i].current_bid = 0.0;
    items[i].num_bids = 0;
  }

  // Initialize the bids
  for (int i = 0; i < MAX_BIDS; i++) {
    bids[i].item_id = 0;
    bids[i].bidder_name = NULL;
    bids[i].bid_amount = 0.0;
  }
}

// Add an item to the auction system
void add_item(int id, char *name, float reserve_price) {
  // Check if the item id is valid
  if (id < 0 || id >= MAX_ITEMS) {
    fprintf(stderr, "Invalid item id: %d\n", id);
    return;
  }

  // Check if the item name is valid
  if (name == NULL || strlen(name) == 0) {
    fprintf(stderr, "Invalid item name: %s\n", name);
    return;
  }

  // Check if the reserve price is valid
  if (reserve_price < 0.0) {
    fprintf(stderr, "Invalid reserve price: %f\n", reserve_price);
    return;
  }

  // Add the item to the array
  items[id].id = id;
  items[id].name = strdup(name);
  items[id].reserve_price = reserve_price;
  items[id].current_bid = 0.0;
  items[id].num_bids = 0;
}

// Add a bid to the auction system
void add_bid(int item_id, char *bidder_name, float bid_amount) {
  // Check if the item id is valid
  if (item_id < 0 || item_id >= MAX_ITEMS) {
    fprintf(stderr, "Invalid item id: %d\n", item_id);
    return;
  }

  // Check if the bidder name is valid
  if (bidder_name == NULL || strlen(bidder_name) == 0) {
    fprintf(stderr, "Invalid bidder name: %s\n", bidder_name);
    return;
  }

  // Check if the bid amount is valid
  if (bid_amount < 0.0) {
    fprintf(stderr, "Invalid bid amount: %f\n", bid_amount);
    return;
  }

  // Check if the bid amount is higher than the current bid
  if (bid_amount <= items[item_id].current_bid) {
    fprintf(stderr, "Bid amount must be higher than the current bid: %f\n", items[item_id].current_bid);
    return;
  }

  // Add the bid to the array
  bids[items[item_id].num_bids].item_id = item_id;
  bids[items[item_id].num_bids].bidder_name = strdup(bidder_name);
  bids[items[item_id].num_bids].bid_amount = bid_amount;
  items[item_id].num_bids++;
  items[item_id].current_bid = bid_amount;
}

// Print the current state of the auction system
void print_auction_system() {
  // Print the header
  printf("Current state of the auction system:\n");
  printf("----------------------------------\n");
  printf("Item ID | Item Name | Reserve Price | Current Bid | Number of Bids\n");

  // Print the items
  for (int i = 0; i < MAX_ITEMS; i++) {
    printf("%d | %s | %f | %f | %d\n", items[i].id, items[i].name, items[i].reserve_price, items[i].current_bid, items[i].num_bids);
  }

  // Print the footer
  printf("----------------------------------\n");
}

// Main function
int main() {
  // Initialize the auction system
  init_auction_system();

  // Add some items to the auction system
  add_item(0, "Painting", 100.0);
  add_item(1, "Sculpture", 200.0);
  add_item(2, "Vase", 300.0);

  // Print the current state of the auction system
  print_auction_system();

  // Add some bids to the auction system
  add_bid(0, "John", 110.0);
  add_bid(1, "Mary", 210.0);
  add_bid(2, "Bob", 310.0);

  // Print the current state of the auction system
  print_auction_system();

  return 0;
}