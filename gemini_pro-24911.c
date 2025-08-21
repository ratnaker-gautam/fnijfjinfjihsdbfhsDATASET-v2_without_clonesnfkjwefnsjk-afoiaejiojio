//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item struct
typedef struct item {
  char name[50];
  float price;
  int bids;
} item;

// Bidder struct
typedef struct bidder {
  char name[50];
  float budget;
  int items_won;
} bidder;

// Function to compare bids
int compare_bids(const void *a, const void *b) {
  item *item1 = (item *)a;
  item *item2 = (item *)b;
  return (item2->price - item1->price);
}

// Function to compare bidders
int compare_bidders(const void *a, const void *b) {
  bidder *bidder1 = (bidder *)a;
  bidder *bidder2 = (bidder *)b;
  return (bidder2->budget - bidder1->budget);
}

// Main function
int main() {
  // Initialize items
  item items[] = {
    {"Painting", 100.0, 0},
    {"Sculpture", 200.0, 0},
    {"Vase", 50.0, 0},
    {"Clock", 75.0, 0},
    {"Rug", 150.0, 0}
  };

  // Initialize bidders
  bidder bidders[] = {
    {"Alice", 500.0, 0},
    {"Bob", 300.0, 0},
    {"Carol", 200.0, 0},
    {"Dave", 100.0, 0},
    {"Eve", 400.0, 0}
  };

  // Sort items by price (highest to lowest)
  qsort(items, sizeof(items) / sizeof(item), sizeof(item), compare_bids);

  // Sort bidders by budget (highest to lowest)
  qsort(bidders, sizeof(bidders) / sizeof(bidder), sizeof(bidder), compare_bidders);

  // Run auction
  for (int i = 0; i < sizeof(items) / sizeof(item); i++) {
    item *item = &items[i];

    // Find highest bidder
    bidder *highest_bidder = NULL;
    for (int j = 0; j < sizeof(bidders) / sizeof(bidder); j++) {
      bidder *bidder = &bidders[j];
      if (bidder->budget >= item->price) {
        if (!highest_bidder || bidder->budget > highest_bidder->budget) {
          highest_bidder = bidder;
        }
      }
    }

    // If there is a highest bidder, award the item to them
    if (highest_bidder) {
      highest_bidder->budget -= item->price;
      item->bids++;
      highest_bidder->items_won++;
      printf("%s won %s for $%.2f\n", highest_bidder->name, item->name, item->price);
    }
  }

  return 0;
}