//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
  char name[50];
  float price;
  int quantity;
};

struct Bid {
  char username[50];
  float amount;
};

struct Auction {
  struct Item item;
  struct Bid* bids;
  int num_bids;
  int current_bidder;
};

int main() {
  // Create an auction for a painting called "Mona Lisa"
  struct Auction auction;
  strcpy(auction.item.name, "Mona Lisa");
  auction.item.price = 1000000;
  auction.item.quantity = 1;
  auction.bids = malloc(sizeof(struct Bid) * 10);
  auction.num_bids = 0;
  auction.current_bidder = -1;

  // Register some bidders
  char* usernames[] = {"Alice", "Bob", "Carol", "Dave", "Eve"};
  int num_bidders = 5;

  for (int i = 0; i < num_bidders; i++) {
    struct Bid bid;
    strcpy(bid.username, usernames[i]);
    bid.amount = 0;
    auction.bids[i] = bid;
  }

  // Start the auction
  while (auction.current_bidder == -1) {
    // Display the current highest bid
    float highest_bid = 0;
    int highest_bidder = -1;
    for (int i = 0; i < auction.num_bids; i++) {
      if (auction.bids[i].amount > highest_bid) {
        highest_bid = auction.bids[i].amount;
        highest_bidder = i;
      }
    }
    printf("Current highest bid: $%.2f by %s\n", highest_bid, auction.bids[highest_bidder].username);

    // Get a bid from a bidder
    int bidder_index;
    float bid_amount;
    printf("Enter your username: ");
    scanf("%s", usernames);
    printf("Enter your bid amount: ");
    scanf("%f", &bid_amount);

    // Find the bidder's index
    for (int i = 0; i < num_bidders; i++) {
      if (strcmp(usernames, auction.bids[i].username) == 0) {
        bidder_index = i;
        break;
      }
    }

    // Check if the bid is valid
    if (bid_amount > highest_bid) {
      // Update the current highest bid
      auction.bids[bidder_index].amount = bid_amount;
      auction.current_bidder = bidder_index;
    } else {
      // The bid is invalid
      printf("Your bid is invalid. Please enter a higher bid.\n");
    }
  }

  // The auction is over. Announce the winner.
  printf("The auction is over. The winner is %s with a bid of $%.2f.\n",
         auction.bids[auction.current_bidder].username, auction.bids[auction.current_bidder].amount);

  // Free the memory allocated for the bids
  free(auction.bids);

  return 0;
}