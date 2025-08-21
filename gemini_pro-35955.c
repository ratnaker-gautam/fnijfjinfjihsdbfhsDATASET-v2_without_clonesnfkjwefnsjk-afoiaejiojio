//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Bid structure
typedef struct {
  char *item;
  int bid;
  char *bidder;
} Bid;

// Auction structure
typedef struct {
  char *name;
  Bid *bids;
  int num_bids;
} Auction;

// Create a new auction
Auction *new_auction(char *name) {
  Auction *auction = malloc(sizeof(Auction));
  auction->name = name;
  auction->bids = NULL;
  auction->num_bids = 0;
  return auction;
}

// Add a bid to an auction
void add_bid(Auction *auction, Bid *bid) {
  auction->bids = realloc(auction->bids, (auction->num_bids + 1) * sizeof(Bid));
  auction->bids[auction->num_bids] = *bid;
  auction->num_bids++;
}

// Get the highest bid for an item
Bid *get_highest_bid(Auction *auction, char *item) {
  Bid *highest_bid = NULL;
  for (int i = 0; i < auction->num_bids; i++) {
    if (strcmp(auction->bids[i].item, item) == 0 && (highest_bid == NULL || auction->bids[i].bid > highest_bid->bid)) {
      highest_bid = &auction->bids[i];
    }
  }
  return highest_bid;
}

// Print the auction results
void print_results(Auction *auction) {
  printf("Auction results for %s:\n", auction->name);
  for (int i = 0; i < auction->num_bids; i++) {
    printf("%s: %d (%s)\n", auction->bids[i].item, auction->bids[i].bid, auction->bids[i].bidder);
  }
}

// Free the memory allocated for an auction
void free_auction(Auction *auction) {
  free(auction->name);
  for (int i = 0; i < auction->num_bids; i++) {
    free(auction->bids[i].item);
    free(auction->bids[i].bidder);
  }
  free(auction->bids);
  free(auction);
}

int main() {
  // Create a new auction
  Auction *auction = new_auction("My Auction");

  // Add some bids to the auction
  Bid bid1 = {"Item 1", 100, "Bidder 1"};
  add_bid(auction, &bid1);
  Bid bid2 = {"Item 2", 200, "Bidder 2"};
  add_bid(auction, &bid2);
  Bid bid3 = {"Item 3", 300, "Bidder 3"};
  add_bid(auction, &bid3);

  // Get the highest bid for each item
  Bid *highest_bid1 = get_highest_bid(auction, "Item 1");
  Bid *highest_bid2 = get_highest_bid(auction, "Item 2");
  Bid *highest_bid3 = get_highest_bid(auction, "Item 3");

  // Print the auction results
  printf("Highest bid for Item 1: %d (%s)\n", highest_bid1->bid, highest_bid1->bidder);
  printf("Highest bid for Item 2: %d (%s)\n", highest_bid2->bid, highest_bid2->bidder);
  printf("Highest bid for Item 3: %d (%s)\n", highest_bid3->bid, highest_bid3->bidder);

  // Free the memory allocated for the auction
  free_auction(auction);

  return 0;
}