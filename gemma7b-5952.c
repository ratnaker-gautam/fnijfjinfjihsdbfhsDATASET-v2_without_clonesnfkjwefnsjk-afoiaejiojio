//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_AUCTIONS 10
#define MAX_BIDS 20

typedef struct Auction {
  char name[20];
  int start_price;
  int reserve_price;
  int current_bid;
  struct Bid *bids;
} Auction;

typedef struct Bid {
  char bidder_name[20];
  int bid_amount;
  struct Bid *next;
} Bid;

Auction auctions[MAX_AUCTIONS];

void init_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    auctions[i].name[0] = '\0';
    auctions[i].start_price = 0;
    auctions[i].reserve_price = 0;
    auctions[i].current_bid = 0;
    auctions[i].bids = NULL;
  }
}

void add_auction(char *name, int start_price, int reserve_price) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].name[0] == '\0') {
      strcpy(auctions[i].name, name);
      auctions[i].start_price = start_price;
      auctions[i].reserve_price = reserve_price;
      auctions[i].current_bid = 0;
      auctions[i].bids = NULL;
      return;
    }
  }

  printf("Error: No more auctions available.\n");
}

void place_bid(char *bidder_name, int bid_amount) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (strcmp(auctions[i].name, bidder_name) == 0) {
      Bid *new_bid = malloc(sizeof(Bid));
      new_bid->bidder_name[0] = '\0';
      strcpy(new_bid->bidder_name, bidder_name);
      new_bid->bid_amount = bid_amount;
      new_bid->next = auctions[i].bids;
      auctions[i].bids = new_bid;

      if (new_bid->bid_amount > auctions[i].current_bid) {
        auctions[i].current_bid = new_bid->bid_amount;
      }

      return;
    }
  }

  printf("Error: Invalid bidder or auction.\n");
}

void print_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].name[0] != '\0') {
      printf("Auction: %s\n", auctions[i].name);
      printf("Start Price: %d\n", auctions[i].start_price);
      printf("Reserve Price: %d\n", auctions[i].reserve_price);
      printf("Current Bid: %d\n", auctions[i].current_bid);
      printf("Bids:\n");
      for (Bid *bid = auctions[i].bids; bid; bid = bid->next) {
        printf("  %s: %d\n", bid->bidder_name, bid->bid_amount);
      }
      printf("\n");
    }
  }
}

int main() {
  init_auctions();

  add_auction("Luxury Watch", 10000, 8000);
  add_auction("Rare Painting", 5000, 3000);
  add_auction("Antique Car", 20000, 15000);

  place_bid("John Doe", 12000);
  place_bid("Jane Doe", 8000);
  place_bid("Bill Smith", 10000);

  print_auctions();

  return 0;
}