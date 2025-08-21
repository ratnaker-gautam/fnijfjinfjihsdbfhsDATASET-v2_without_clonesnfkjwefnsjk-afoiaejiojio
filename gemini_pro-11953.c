//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

struct Item {
  int id;
  char name[50];
  float reserve_price;
  float current_bid;
  int num_bids;
  int winner_id;
};

struct Bid {
  int item_id;
  int bidder_id;
  float amount;
};

struct Auction {
  struct Item items[MAX_ITEMS];
  int num_items;
  struct Bid bids[MAX_BIDS];
  int num_bids;
  int current_item_id;
};

void initialize_auction(struct Auction *auction) {
  auction->num_items = 0;
  auction->num_bids = 0;
  auction->current_item_id = -1;
}

void add_item(struct Auction *auction, int id, char *name, float reserve_price) {
  if (auction->num_items >= MAX_ITEMS) {
    printf("Error: Too many items\n");
    return;
  }

  auction->items[auction->num_items].id = id;
  strcpy(auction->items[auction->num_items].name, name);
  auction->items[auction->num_items].reserve_price = reserve_price;
  auction->items[auction->num_items].current_bid = 0.0;
  auction->items[auction->num_items].num_bids = 0;
  auction->items[auction->num_items].winner_id = -1;

  auction->num_items++;
}

void add_bid(struct Auction *auction, int item_id, int bidder_id, float amount) {
  if (auction->num_bids >= MAX_BIDS) {
    printf("Error: Too many bids\n");
    return;
  }

  if (item_id < 0 || item_id >= auction->num_items) {
    printf("Error: Invalid item ID\n");
    return;
  }

  if (amount < auction->items[item_id].current_bid) {
    printf("Error: Bid amount is too low\n");
    return;
  }

  auction->bids[auction->num_bids].item_id = item_id;
  auction->bids[auction->num_bids].bidder_id = bidder_id;
  auction->bids[auction->num_bids].amount = amount;

  auction->items[item_id].current_bid = amount;
  auction->items[item_id].num_bids++;

  auction->num_bids++;
}

void close_item(struct Auction *auction, int item_id) {
  if (item_id < 0 || item_id >= auction->num_items) {
    printf("Error: Invalid item ID\n");
    return;
  }

  if (auction->items[item_id].current_bid < auction->items[item_id].reserve_price) {
    printf("Item %d did not meet reserve price\n", item_id);
    return;
  }

  int winner_id = -1;
  float highest_bid = 0.0;

  for (int i = 0; i < auction->num_bids; i++) {
    if (auction->bids[i].item_id == item_id && auction->bids[i].amount > highest_bid) {
      winner_id = auction->bids[i].bidder_id;
      highest_bid = auction->bids[i].amount;
    }
  }

  auction->items[item_id].winner_id = winner_id;
}

void close_auction(struct Auction *auction) {
  for (int i = 0; i < auction->num_items; i++) {
    close_item(auction, i);
  }
}

void print_item(struct Item item) {
  printf("Item ID: %d\n", item.id);
  printf("Name: %s\n", item.name);
  printf("Reserve Price: %.2f\n", item.reserve_price);
  printf("Current Bid: %.2f\n", item.current_bid);
  printf("Number of Bids: %d\n", item.num_bids);
  printf("Winner ID: %d\n", item.winner_id);
}

void print_auction(struct Auction *auction) {
  printf("Auction Information\n");
  printf("---------------------\n");
  printf("Number of Items: %d\n", auction->num_items);
  printf("Number of Bids: %d\n", auction->num_bids);
  printf("Current Item ID: %d\n", auction->current_item_id);
  printf("\n");

  for (int i = 0; i < auction->num_items; i++) {
    print_item(auction->items[i]);
    printf("\n");
  }
}

int main() {
  struct Auction auction;
  initialize_auction(&auction);

  add_item(&auction, 1, "Painting", 100.0);
  add_item(&auction, 2, "Sculpture", 200.0);
  add_item(&auction, 3, "Vase", 50.0);

  add_bid(&auction, 1, 1, 110.0);
  add_bid(&auction, 2, 2, 210.0);
  add_bid(&auction, 3, 3, 60.0);

  close_auction(&auction);

  print_auction(&auction);

  return 0;
}