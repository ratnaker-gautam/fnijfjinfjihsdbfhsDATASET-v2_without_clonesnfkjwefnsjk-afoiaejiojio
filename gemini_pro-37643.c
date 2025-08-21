//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item structure
typedef struct Item {
  char name[50];
  int price;
  int quantity;
} Item;

// Bid structure
typedef struct Bid {
  int bidder_id;
  int price;
} Bid;

// User structure
typedef struct User {
  int id;
  char name[50];
  int balance;
} User;

// Auction structure
typedef struct Auction {
  Item item;
  Bid highest_bid;
  int num_bids;
  int time_remaining;
} Auction;

// Create a new item
Item create_item(char *name, int price, int quantity) {
  Item item;
  strcpy(item.name, name);
  item.price = price;
  item.quantity = quantity;
  return item;
}

// Create a new bid
Bid create_bid(int bidder_id, int price) {
  Bid bid;
  bid.bidder_id = bidder_id;
  bid.price = price;
  return bid;
}

// Create a new user
User create_user(int id, char *name, int balance) {
  User user;
  user.id = id;
  strcpy(user.name, name);
  user.balance = balance;
  return user;
}

// Create a new auction
Auction create_auction(Item item, int time_remaining) {
  Auction auction;
  auction.item = item;
  auction.highest_bid = create_bid(0, 0);
  auction.num_bids = 0;
  auction.time_remaining = time_remaining;
  return auction;
}

// Print an item
void print_item(Item item) {
  printf("Name: %s\n", item.name);
  printf("Price: %d\n", item.price);
  printf("Quantity: %d\n", item.quantity);
}

// Print a bid
void print_bid(Bid bid) {
  printf("Bidder ID: %d\n", bid.bidder_id);
  printf("Price: %d\n", bid.price);
}

// Print a user
void print_user(User user) {
  printf("ID: %d\n", user.id);
  printf("Name: %s\n", user.name);
  printf("Balance: %d\n", user.balance);
}

// Print an auction
void print_auction(Auction auction) {
  printf("Item:\n");
  print_item(auction.item);
  printf("Highest Bid:\n");
  print_bid(auction.highest_bid);
  printf("Number of Bids: %d\n", auction.num_bids);
  printf("Time Remaining: %d\n", auction.time_remaining);
}

// Main function
int main() {
  // Create an item
  Item item = create_item("iPhone 13 Pro Max", 1000, 10);

  // Create a user
  User user = create_user(1, "John Doe", 10000);

  // Create an auction
  Auction auction = create_auction(item, 60);

  // Place a bid
  Bid bid = create_bid(user.id, 1100);
  auction.highest_bid = bid;
  auction.num_bids++;

  // Print the auction
  print_auction(auction);

  return 0;
}