//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bidders
#define MAX_BIDDERS 10

// Define the maximum number of items
#define MAX_ITEMS 10

// Define the maximum bid amount
#define MAX_BID_AMOUNT 1000

// Define the data structure for a bid
typedef struct {
  int bidder_id;
  int item_id;
  int bid_amount;
} Bid;

// Define the data structure for an item
typedef struct {
  int item_id;
  int reserve_price;
  int highest_bid;
  int winning_bidder;
} Item;

// Define the data structure for the auction system
typedef struct {
  Item items[MAX_ITEMS];
  Bid bids[MAX_BIDDERS];
  int num_bidders;
  int num_items;
} AuctionSystem;

// Function to initialize the auction system
void initialize_auction_system(AuctionSystem *auction_system) {
  // Initialize the items
  for (int i = 0; i < MAX_ITEMS; i++) {
    auction_system->items[i].item_id = i;
    auction_system->items[i].reserve_price = rand() % MAX_BID_AMOUNT;
    auction_system->items[i].highest_bid = 0;
    auction_system->items[i].winning_bidder = -1;
  }

  // Initialize the bidders
  for (int i = 0; i < MAX_BIDDERS; i++) {
    auction_system->bids[i].bidder_id = i;
    auction_system->bids[i].item_id = -1;
    auction_system->bids[i].bid_amount = 0;
  }

  // Set the number of bidders and items
  auction_system->num_bidders = 0;
  auction_system->num_items = 0;
}

// Function to add a bidder to the auction system
void add_bidder(AuctionSystem *auction_system, int bidder_id) {
  if (auction_system->num_bidders < MAX_BIDDERS) {
    auction_system->bids[auction_system->num_bidders].bidder_id = bidder_id;
    auction_system->num_bidders++;
  } else {
    printf("Error: Maximum number of bidders reached\n");
  }
}

// Function to add an item to the auction system
void add_item(AuctionSystem *auction_system, int item_id) {
  if (auction_system->num_items < MAX_ITEMS) {
    auction_system->items[auction_system->num_items].item_id = item_id;
    auction_system->num_items++;
  } else {
    printf("Error: Maximum number of items reached\n");
  }
}

// Function to place a bid
void place_bid(AuctionSystem *auction_system, int bidder_id, int item_id, int bid_amount) {
  if (bid_amount >= auction_system->items[item_id].reserve_price) {
    auction_system->bids[bidder_id].item_id = item_id;
    auction_system->bids[bidder_id].bid_amount = bid_amount;

    if (bid_amount > auction_system->items[item_id].highest_bid) {
      auction_system->items[item_id].highest_bid = bid_amount;
      auction_system->items[item_id].winning_bidder = bidder_id;
    }
  } else {
    printf("Error: Bid amount below reserve price\n");
  }
}

// Function to end the auction
void end_auction(AuctionSystem *auction_system) {
  for (int i = 0; i < auction_system->num_items; i++)
    printf("Item %d won by bidder %d with bid amount %d\n", auction_system->items[i].item_id, auction_system->items[i].winning_bidder, auction_system->items[i].highest_bid);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the auction system
  AuctionSystem auction_system;
  initialize_auction_system(&auction_system);

  // Add bidders and items to the auction system
  add_bidder(&auction_system, 1);
  add_bidder(&auction_system, 2);
  add_bidder(&auction_system, 3);
  add_item(&auction_system, 1);
  add_item(&auction_system, 2);
  add_item(&auction_system, 3);

  // Place bids
  place_bid(&auction_system, 1, 1, 100);
  place_bid(&auction_system, 2, 1, 150);
  place_bid(&auction_system, 3, 1, 200);
  place_bid(&auction_system, 1, 2, 100);
  place_bid(&auction_system, 2, 2, 150);
  place_bid(&auction_system, 3, 2, 200);
  place_bid(&auction_system, 1, 3, 100);
  place_bid(&auction_system, 2, 3, 150);
  place_bid(&auction_system, 3, 3, 200);

  // End the auction
  end_auction(&auction_system);

  return 0;
}