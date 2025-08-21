//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent an auction item
typedef struct AuctionItem {
  int id;
  char *name;
  float reserve_price;
  float current_bid;
  int highest_bidder_id;
  int is_sold;
} AuctionItem;

// Structure to represent a bidder
typedef struct Bidder {
  int id;
  char *name;
  float balance;
} Bidder;

// Array of auction items
AuctionItem items[] = {
  {1, "Painting", 1000.0, 0.0, 0, 0},
  {2, "Sculpture", 500.0, 0.0, 0, 0},
  {3, "Vase", 200.0, 0.0, 0, 0},
  {4, "Clock", 100.0, 0.0, 0, 0},
  {5, "Book", 50.0, 0.0, 0, 0},
};

// Array of bidders
Bidder bidders[] = {
  {1, "Alice", 10000.0},
  {2, "Bob", 5000.0},
  {3, "Carol", 2000.0},
  {4, "Dave", 1000.0},
  {5, "Eve", 500.0},
};

// Function to print the auction items
void print_items(AuctionItem *items, int num_items) {
  printf("Auction Items:\n");
  for (int i = 0; i < num_items; i++) {
    printf("  %d: %s (reserve price: $%.2f)\n", items[i].id, items[i].name, items[i].reserve_price);
  }
}

// Function to print the bidders
void print_bidders(Bidder *bidders, int num_bidders) {
  printf("Bidders:\n");
  for (int i = 0; i < num_bidders; i++) {
    printf("  %d: %s (balance: $%.2f)\n", bidders[i].id, bidders[i].name, bidders[i].balance);
  }
}

// Function to get a random number between two values
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to simulate an auction
void simulate_auction(AuctionItem *items, int num_items, Bidder *bidders, int num_bidders) {
  // Initialize the random number generator
  srand(time(NULL));

  // Loop through each auction item
  for (int i = 0; i < num_items; i++) {
    // Get a random number of bids for this item
    int num_bids = get_random_number(1, 5);

    // Loop through each bid
    for (int j = 0; j < num_bids; j++) {
      // Get a random bidder
      int bidder_id = get_random_number(1, num_bidders);
      Bidder *bidder = &bidders[bidder_id - 1];

      // Get a random bid amount
      float bid_amount = get_random_number(items[i].reserve_price, bidder->balance);

      // Check if the bid is higher than the current highest bid
      if (bid_amount > items[i].current_bid) {
        // Update the current highest bid
        items[i].current_bid = bid_amount;

        // Update the highest bidder ID
        items[i].highest_bidder_id = bidder_id;
      }
    }

    // Check if the item has been sold
    if (items[i].current_bid >= items[i].reserve_price) {
      items[i].is_sold = 1;
    }
  }
}

// Function to print the auction results
void print_results(AuctionItem *items, int num_items, Bidder *bidders, int num_bidders) {
  printf("Auction Results:\n");
  for (int i = 0; i < num_items; i++) {
    printf("  %s", items[i].name);
    if (items[i].is_sold) {
      printf(" was sold to %s for $%.2f\n", bidders[items[i].highest_bidder_id - 1].name, items[i].current_bid);
    } else {
      printf(" was not sold (reserve price: $%.2f)\n", items[i].reserve_price);
    }
  }
}

// Main function
int main() {
  // Print the auction items
  print_items(items, 5);

  // Print the bidders
  print_bidders(bidders, 5);

  // Simulate the auction
  simulate_auction(items, 5, bidders, 5);

  // Print the auction results
  print_results(items, 5, bidders, 5);

  return 0;
}