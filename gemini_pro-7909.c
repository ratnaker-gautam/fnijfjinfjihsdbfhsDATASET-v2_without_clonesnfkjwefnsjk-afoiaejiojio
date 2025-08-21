//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
  int id;
  char name[100];
  double starting_price;
  double current_bid;
  int num_bids;
  int winner_id;
} Item;

typedef struct {
  int id;
  char name[100];
  double bid_amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

int num_items = 0;
int num_bids = 0;

void add_item(Item item) {
  if (num_items >= MAX_ITEMS) {
    printf("Error: Maximum number of items reached.\n");
    return;
  }
  items[num_items++] = item;
}

void add_bid(Bid bid) {
  if (num_bids >= MAX_BIDS) {
    printf("Error: Maximum number of bids reached.\n");
    return;
  }
  bids[num_bids++] = bid;
}

void print_items() {
  printf("Items:\n");
  for (int i = 0; i < num_items; i++) {
    printf("ID: %d, Name: %s, Starting Price: %.2f\n", items[i].id, items[i].name,
           items[i].starting_price);
  }
}

void print_bids() {
  printf("Bids:\n");
  for (int i = 0; i < num_bids; i++) {
    printf("ID: %d, Name: %s, Bid Amount: %.2f\n", bids[i].id, bids[i].name, bids[i].bid_amount);
  }
}

void process_bids() {
  for (int i = 0; i < num_bids; i++) {
    for (int j = 0; j < num_items; j++) {
      if (bids[i].id == items[j].id) {
        if (bids[i].bid_amount > items[j].current_bid) {
          items[j].current_bid = bids[i].bid_amount;
          items[j].winner_id = bids[i].id;
        }
      }
    }
  }
}

void print_winners() {
  printf("Winners:\n");
  for (int i = 0; i < num_items; i++) {
    printf("ID: %d, Winner: %s\n", items[i].id, bids[items[i].winner_id].name);
  }
}

int main() {
  // Add items to the auction
  Item item1 = {1, "Item 1", 10.00, 10.00, 0, 0};
  Item item2 = {2, "Item 2", 20.00, 20.00, 0, 0};
  Item item3 = {3, "Item 3", 30.00, 30.00, 0, 0};
  add_item(item1);
  add_item(item2);
  add_item(item3);

  // Print the items
  print_items();

  // Add bids to the auction
  Bid bid1 = {1, "Bidder 1", 12.00};
  Bid bid2 = {2, "Bidder 2", 22.00};
  Bid bid3 = {3, "Bidder 3", 32.00};
  add_bid(bid1);
  add_bid(bid2);
  add_bid(bid3);

  // Print the bids
  print_bids();

  // Process the bids
  process_bids();

  // Print the winners
  print_winners();

  return 0;
}