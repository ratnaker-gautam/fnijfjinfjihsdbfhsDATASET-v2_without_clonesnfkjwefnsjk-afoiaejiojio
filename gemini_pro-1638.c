//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the auction item struct
typedef struct {
  char *name;
  float starting_price;
  float current_price;
  int num_bids;
} auction_item;

// Define the auction struct
typedef struct {
  char *name;
  int num_items;
  auction_item *items;
} auction;

// Create a new auction
auction *create_auction(char *name, int num_items) {
  auction *new_auction = malloc(sizeof(auction));
  new_auction->name = malloc(strlen(name) + 1);
  strcpy(new_auction->name, name);
  new_auction->num_items = num_items;
  new_auction->items = malloc(sizeof(auction_item) * num_items);
  return new_auction;
}

// Add an item to an auction
void add_item_to_auction(auction *auction, auction_item item) {
  auction->items[auction->num_items] = item;
  auction->num_items++;
}

// Get the current price of an item
float get_current_price(auction_item item) {
  return item.current_price;
}

// Place a bid on an item
void place_bid(auction_item *item, float bid) {
  if (bid > item->current_price) {
    item->current_price = bid;
    item->num_bids++;
  }
}

// Print the auction details
void print_auction(auction *auction) {
  printf("Auction Name: %s\n", auction->name);
  printf("Number of Items: %d\n", auction->num_items);
  for (int i = 0; i < auction->num_items; i++) {
    printf("Item %d:\n", i + 1);
    printf("  Name: %s\n", auction->items[i].name);
    printf("  Starting Price: %.2f\n", auction->items[i].starting_price);
    printf("  Current Price: %.2f\n", auction->items[i].current_price);
    printf("  Number of Bids: %d\n", auction->items[i].num_bids);
  }
}

int main() {
  // Create a new auction
  auction *my_auction = create_auction("My Awesome Auction", 3);

  // Add items to the auction
  auction_item item1 = {"iPhone 13 Pro Max", 999.99, 999.99, 0};
  add_item_to_auction(my_auction, item1);
  auction_item item2 = {"MacBook Pro 14-inch", 1999.99, 1999.99, 0};
  add_item_to_auction(my_auction, item2);
  auction_item item3 = {"Apple Watch Series 7", 399.99, 399.99, 0};
  add_item_to_auction(my_auction, item3);

  // Print the auction details
  print_auction(my_auction);

  // Place bids on the items
  place_bid(&my_auction->items[0], 1050.00);
  place_bid(&my_auction->items[1], 2100.00);
  place_bid(&my_auction->items[2], 420.00);

  // Print the updated auction details
  print_auction(my_auction);

  return 0;
}