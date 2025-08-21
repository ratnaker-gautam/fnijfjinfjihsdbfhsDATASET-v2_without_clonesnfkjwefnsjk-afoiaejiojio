//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_AUCTIONS 10
#define MAX_BIDDERS 5

typedef struct Auction {
  char name[20];
  int start_price;
  int reserve_price;
  int current_bid;
  int num_bids;
  time_t start_time;
  time_t end_time;
} Auction;

typedef struct Bidder {
  char name[20];
  int bids_placed;
  int total_spent;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDDERS];

void initialize_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    auctions[i].name[0] = '\0';
    auctions[i].start_price = 0;
    auctions[i].reserve_price = 0;
    auctions[i].current_bid = 0;
    auctions[i].num_bids = 0;
    auctions[i].start_time = 0;
    auctions[i].end_time = 0;
  }
}

void initialize_bidders() {
  for (int i = 0; i < MAX_BIDDERS; i++) {
    bidders[i].name[0] = '\0';
    bidders[i].bids_placed = 0;
    bidders[i].total_spent = 0;
  }
}

void place_bid(char *bidder_name, int bid_amount) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].current_bid < bid_amount) {
      auctions[i].current_bid = bid_amount;
      auctions[i].num_bids++;
    }
  }

  for (int i = 0; i < MAX_BIDDERS; i++) {
    if (strcmp(bidders[i].name, bidder_name) == 0) {
      bidders[i].bids_placed++;
      bidders[i].total_spent += bid_amount;
    }
  }
}

void print_auction_results() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    printf("Auction Name: %s\n", auctions[i].name);
    printf("Start Price: %d\n", auctions[i].start_price);
    printf("Reserve Price: %d\n", auctions[i].reserve_price);
    printf("Current Bid: %d\n", auctions[i].current_bid);
    printf("Number of Bids: %d\n", auctions[i].num_bids);
    printf("Start Time: %ld\n", auctions[i].start_time);
    printf("End Time: %ld\n", auctions[i].end_time);
    printf("\n");
  }
}

int main() {
  initialize_auctions();
  initialize_bidders();

  place_bid("John Doe", 100);
  place_bid("Jane Doe", 120);
  place_bid("Peter Pan", 150);

  print_auction_results();

  return 0;
}