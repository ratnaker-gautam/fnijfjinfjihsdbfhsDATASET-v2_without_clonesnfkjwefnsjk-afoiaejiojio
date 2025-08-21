//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: realistic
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
  char description[500];
  float starting_price;
  float current_price;
  int num_bids;
  int winning_bid_id;
} Item;

// Define the bid structure
typedef struct {
  int id;
  int item_id;
  float amount;
} Bid;

// Create an array of items
Item items[MAX_ITEMS];

// Create an array of bids
Bid bids[MAX_BIDS];

// Initialize the number of items and bids
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(char *name, char *description, float starting_price) {
  // Create a new item
  Item item;
  item.id = num_items;
  strcpy(item.name, name);
  strcpy(item.description, description);
  item.starting_price = starting_price;
  item.current_price = starting_price;
  item.num_bids = 0;
  item.winning_bid_id = -1;

  // Add the item to the array of items
  items[num_items] = item;

  // Increment the number of items
  num_items++;
}

// Function to add a bid to the auction
void add_bid(int item_id, float amount) {
  // Create a new bid
  Bid bid;
  bid.id = num_bids;
  bid.item_id = item_id;
  bid.amount = amount;

  // Add the bid to the array of bids
  bids[num_bids] = bid;

  // Increment the number of bids
  num_bids++;

  // Update the current price of the item
  items[item_id].current_price = amount;

  // Update the winning bid ID
  items[item_id].winning_bid_id = bid.id;
}

// Function to print the details of an item
void print_item(Item item) {
  printf("Item ID: %d\n", item.id);
  printf("Name: %s\n", item.name);
  printf("Description: %s\n", item.description);
  printf("Starting Price: %.2f\n", item.starting_price);
  printf("Current Price: %.2f\n", item.current_price);
  printf("Number of Bids: %d\n", item.num_bids);
  printf("Winning Bid ID: %d\n", item.winning_bid_id);
}

// Function to print the details of a bid
void print_bid(Bid bid) {
  printf("Bid ID: %d\n", bid.id);
  printf("Item ID: %d\n", bid.item_id);
  printf("Amount: %.2f\n", bid.amount);
}

// Function to print the list of items
void print_items() {
  for (int i = 0; i < num_items; i++) {
    print_item(items[i]);
    printf("\n");
  }
}

// Function to print the list of bids
void print_bids() {
  for (int i = 0; i < num_bids; i++) {
    print_bid(bids[i]);
    printf("\n");
  }
}

// Function to start the auction
void start_auction() {
  // Print the list of items
  print_items();

  // Get user input for the item ID and bid amount
  int item_id;
  float amount;
  printf("Enter the item ID you want to bid on: ");
  scanf("%d", &item_id);
  printf("Enter the amount you want to bid: ");
  scanf("%f", &amount);

  // Add the bid to the auction
  add_bid(item_id, amount);

  // Print the updated list of bids
  print_bids();
}

// Function to end the auction
void end_auction() {
  // Print the winning bids for each item
  for (int i = 0; i < num_items; i++) {
    int winning_bid_id = items[i].winning_bid_id;
    if (winning_bid_id == -1) {
      printf("Item %d did not receive any bids.\n", items[i].id);
    } else {
      printf("Item %d was won by bid %d for %.2f.\n", items[i].id, winning_bid_id, bids[winning_bid_id].amount);
    }
  }
}

// Main function
int main() {
  // Add some items to the auction
  add_item("Painting", "A beautiful painting of a landscape.", 100.0);
  add_item("Sculpture", "A bronze sculpture of a horse.", 200.0);
  add_item("Vase", "A porcelain vase with intricate designs.", 50.0);

  // Start the auction
  start_auction();

  // End the auction
  end_auction();

  return 0;
}