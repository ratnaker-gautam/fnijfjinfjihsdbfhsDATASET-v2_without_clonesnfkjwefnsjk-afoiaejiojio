//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 5

typedef struct Item {
  char name[20];
  int starting_price;
  int current_price;
  int num_bids;
  struct Bidder *bidders;
} Item;

typedef struct Bidder {
  char name[20];
  int bid;
  struct Bidder *next;
} Bidder;

Item items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];

void initialize_items() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i].name[0] = '\0';
    items[i].starting_price = 0;
    items[i].current_price = 0;
    items[i].num_bids = 0;
    items[i].bidders = NULL;
  }
}

void initialize_bidders() {
  for (int i = 0; i < MAX_BIDDERS; i++) {
    bidders[i].name[0] = '\0';
    bidders[i].bid = 0;
    bidders[i].next = NULL;
  }
}

void add_item(char *name, int starting_price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].starting_price = starting_price;
      items[i].current_price = starting_price;
      items[i].num_bids = 0;
      items[i].bidders = NULL;
      return;
    }
  }
  printf("Error: Item limit exceeded.\n");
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
  printf("Error: Bidder limit exceeded.\n");
}

void start_auction() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].num_bids > 0) {
      int highest_bid = bidders[0].bid;
      for (int j = 1; j < MAX_BIDDERS; j++) {
        if (bidders[j].bid > highest_bid) {
          highest_bid = bidders[j].bid;
        }
      }
      items[i].current_price = highest_bid;
      printf("Item: %s, Current Price: %d\n", items[i].name, items[i].current_price);
    }
  }
}

int main() {
  initialize_items();
  initialize_bidders();

  add_item("Surrealist Painting", 100);
  add_item("Rare Clock", 200);
  add_bidder("John Doe", 150);
  add_bidder("Jane Doe", 120);

  start_auction();

  return 0;
}