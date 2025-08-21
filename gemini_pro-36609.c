//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The star of the show - our Auction Item!
typedef struct AuctionItem {
  int id;
  char* name;
  float reserve_price;
  float current_bid;
  char* highest_bidder;
} AuctionItem;

// The beating heart of our auction - the Bidder!
typedef struct Bidder {
  int id;
  char* name;
  float balance;
} Bidder;

// Our virtual auction house!
typedef struct AuctionHouse {
  AuctionItem* items;
  int num_items;
  Bidder* bidders;
  int num_bidders;
} AuctionHouse;

// Initialize our auction house with some tantalizing items!
AuctionHouse* initialize_auction_house() {
  AuctionHouse* ah = malloc(sizeof(AuctionHouse));
  ah->items = malloc(sizeof(AuctionItem) * 3);
  ah->num_items = 3;

  AuctionItem item1 = {1, "Mona Lisa's Smile", 1000000, 0, NULL};
  AuctionItem item2 = {2, "Van Gogh's Starry Night", 800000, 0, NULL};
  AuctionItem item3 = {3, "Rembrandt's The Night Watch", 600000, 0, NULL};

  ah->items[0] = item1;
  ah->items[1] = item2;
  ah->items[2] = item3;

  ah->bidders = malloc(sizeof(Bidder) * 5);
  ah->num_bidders = 5;

  Bidder bidder1 = {1, "Art Connoisseur", 1500000};
  Bidder bidder2 = {2, "Wealthy Collector", 1200000};
  Bidder bidder3 = {3, "Art Enthusiast", 800000};
  Bidder bidder4 = {4, "Museum Curator", 1000000};
  Bidder bidder5 = {5, "Private Investor", 900000};

  ah->bidders[0] = bidder1;
  ah->bidders[1] = bidder2;
  ah->bidders[2] = bidder3;
  ah->bidders[3] = bidder4;
  ah->bidders[4] = bidder5;

  return ah;
}

// Let the bidding frenzy begin!
void start_auction(AuctionHouse* ah) {
  printf("Welcome to our electrifying Digital Auction!\n");
  printf("Prepare to witness the clash of art enthusiasts and collectors!\n\n");

  for (int i = 0; i < ah->num_items; i++) {
    AuctionItem* item = &ah->items[i];
    printf("Item %d: %s\n", item->id, item->name);
    printf("Reserve Price: $%.2f\n", item->reserve_price);
    printf("Current Bid: $%.2f\n", item->current_bid);
    printf("Highest Bidder: %s\n\n", item->highest_bidder ? item->highest_bidder : "N/A");
  }

  printf("Let the bidding war commence!\n\n");

  int round = 1;
  while (1) {
    printf("Round %d:\n", round++);

    for (int i = 0; i < ah->num_items; i++) {
      AuctionItem* item = &ah->items[i];

      printf("Item %d: %s\n", item->id, item->name);
      printf("Current Bid: $%.2f\n", item->current_bid);

      // Allow bidders to place their bids!
      for (int j = 0; j < ah->num_bidders; j++) {
        Bidder* bidder = &ah->bidders[j];

        printf("Bidder %d (%s): ", bidder->id, bidder->name);
        float bid;
        scanf("%f", &bid);

        // Check if the bid is valid!
        if (bid >= item->current_bid && bid >= item->reserve_price && bid <= bidder->balance) {
          item->current_bid = bid;
          item->highest_bidder = bidder->name;
          bidder->balance -= bid;
          printf("Bid accepted!\n");
        } else {
          printf("Bid rejected. Please check reserve price and your balance.\n");
        }
      }

      printf("\n");
    }

    // Check if any items have reached their reserve prices!
    int all_reserved = 1;
    for (int i = 0; i < ah->num_items; i++) {
      AuctionItem* item = &ah->items[i];
      if (item->current_bid < item->reserve_price) {
        all_reserved = 0;
        break;
      }
    }

    // If all items have reached their reserve prices, the auction is over!
    if (all_reserved) {
      printf("Congratulations to all the winners!\n");
      for (int i = 0; i < ah->num_items; i++) {
        AuctionItem* item = &ah->items[i];
        printf("Item %d (%s) sold to %s for $%.2f\n", item->id, item->name, item->highest_bidder, item->current_bid);
      }
      break;
    }
  }
}

// Main - the grand entrance!
int main() {
  AuctionHouse* ah = initialize_auction_house();
  start_auction(ah);
  return 0;
}