//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 10
#define MAX_BIDS 20

struct Auction {
  char name[20];
  int startingPrice;
  int reservePrice;
  int numBids;
  struct Bid *bids;
};

struct Bid {
  int amount;
  char bidderName[20];
  struct Bid *next;
};

void createAuction(struct Auction *auction) {
  auction->numBids = 0;
  auction->bids = NULL;
  auction->name[0] = '\0';
  auction->startingPrice = 0;
  auction->reservePrice = 0;
}

void addBid(struct Auction *auction, int amount, char *bidderName) {
  struct Bid *newBid = malloc(sizeof(struct Bid));
  newBid->amount = amount;
  strcpy(newBid->bidderName, bidderName);
  newBid->next = NULL;

  if (auction->bids == NULL) {
    auction->bids = newBid;
  } else {
    auction->bids->next = newBid;
  }

  auction->numBids++;
}

int main() {
  struct Auction auctions[MAX_AUCTIONS];

  for (int i = 0; i < MAX_AUCTIONS; i++) {
    createAuction(&auctions[i]);
  }

  // Add bids to auctions
  addBid(&auctions[0], 10, "John Doe");
  addBid(&auctions[0], 12, "Jane Doe");
  addBid(&auctions[1], 15, "Bill Smith");

  // Print bids for each auction
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    printf("Auction: %s\n", auctions[i].name);
    printf("Bids:\n");
    for (struct Bid *bid = auctions[i].bids; bid; bid = bid->next) {
      printf("  Bidder: %s, Amount: %d\n", bid->bidderName, bid->amount);
    }
    printf("\n");
  }

  return 0;
}