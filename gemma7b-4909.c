//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 10

struct Auction {
  char name[20];
  int start_price;
  int reserve_price;
  int current_bid;
  int bidders_count;
};

struct Auction auctions[MAX_AUCTIONS];

void initialize_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    auctions[i].name[0] = '\0';
    auctions[i].start_price = 0;
    auctions[i].reserve_price = 0;
    auctions[i].current_bid = 0;
    auctions[i].bidders_count = 0;
  }
}

void add_auction(char *name, int start_price, int reserve_price) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].name[0] == '\0') {
      strcpy(auctions[i].name, name);
      auctions[i].start_price = start_price;
      auctions[i].reserve_price = reserve_price;
      auctions[i].current_bid = 0;
      auctions[i].bidders_count = 0;
      return;
    }
  }

  printf("Error: No more auctions can be added.\n");
}

void bid(char *name, int bid_amount) {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (strcmp(auctions[i].name, name) == 0) {
      if (auctions[i].current_bid < bid_amount) {
        auctions[i].current_bid = bid_amount;
        auctions[i].bidders_count++;
      } else {
        printf("Error: Your bid is not higher than the current bid.\n");
      }
      return;
    }
  }

  printf("Error: You are not participating in any auctions.\n");
}

void list_auctions() {
  for (int i = 0; i < MAX_AUCTIONS; i++) {
    if (auctions[i].name[0] != '\0') {
      printf("Auction: %s\n", auctions[i].name);
      printf("Start Price: %d\n", auctions[i].start_price);
      printf("Reserve Price: %d\n", auctions[i].reserve_price);
      printf("Current Bid: %d\n", auctions[i].current_bid);
      printf("Number of Bidders: %d\n", auctions[i].bidders_count);
      printf("\n");
    }
  }
}

int main() {
  initialize_auctions();

  add_auction("Gold Watch", 1000, 800);
  add_auction("Diamond Ring", 2000, 1600);
  add_auction("Luxury Car", 3000, 2400);

  bid("John Doe", 1200);
  bid("Jane Doe", 1400);
  bid("Bill Smith", 1600);

  list_auctions();

  return 0;
}