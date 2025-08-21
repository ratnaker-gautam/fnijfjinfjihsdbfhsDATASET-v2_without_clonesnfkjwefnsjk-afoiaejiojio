//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_AUCTIONS 10
#define MAX_BIDDERS 5

typedef struct Auction {
  char name[20];
  int starting_price;
  int current_price;
  int num_bids;
  struct Bidder *bidders;
} Auction;

typedef struct Bidder {
  char name[20];
  int bid;
  struct Bidder *next;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDDERS];

void initialize_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    auctions[i].name[0] = '\0';
    auctions[i].starting_price = 0;
    auctions[i].current_price = 0;
    auctions[i].num_bids = 0;
    auctions[i].bidders = NULL;
  }
}

void initialize_bidders() {
  for (int i = 0; i < MAX_BIDDERS; i++) {
    bidders[i].name[0] = '\0';
    bidders[i].bid = 0;
    bidders[i].next = NULL;
  }
}

void add_auction(char *name, int starting_price) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].name[0] == '\0') {
      strcpy(auctions[i].name, name);
      auctions[i].starting_price = starting_price;
      auctions[i].current_price = starting_price;
      auctions[i].num_bids = 0;
      auctions[i].bidders = NULL;
      return;
    }
  }

  printf("Error: No more auctions can be added.\n");
}

void add_bidder(char *name, int bid) {
  for (int i = 0; i < MAX_BIDDERS; i++) {
    if (bidders[i].name[0] == '\0') {
      strcpy(bidders[i].name, name);
      bidders[i].bid = bid;
      bidders[i].next = NULL;
      return;
    }
  }

  printf("Error: No more bidders can be added.\n");
}

void bid(char *auction_name, char *bidder_name, int new_bid) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (strcmp(auctions[i].name, auction_name) == 0) {
      for (int j = 0; j < MAX_BIDDERS; j++) {
        if (strcmp(bidders[j].name, bidder_name) == 0) {
          if (new_bid > bidders[j].bid) {
            bidders[j].bid = new_bid;
            auctions[i].current_price = new_bid;
            auctions[i].num_bids++;
            return;
          }
        }
      }

      printf("Error: Bid not accepted.\n");
    }
  }

  printf("Error: Auction not found.\n");
}

int main() {
  initialize_auctions();
  initialize_bidders();

  add_auction("Painting", 100);
  add_auction("Sculpture", 200);
  add_auction("Jewelry", 300);

  add_bidder("John", 50);
  add_bidder("Mary", 70);
  add_bidder("Bob", 80);

  bid("Painting", "John", 60);
  bid("Sculpture", "Mary", 90);

  for (int i = 0; i < MAX_AUCTIONS; i++) {
    printf("Auction: %s, Current Price: %d, Number of Bids: %d\n", auctions[i].name, auctions[i].current_price, auctions[i].num_bids);
  }

  return 0;
}