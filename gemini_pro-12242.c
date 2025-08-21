//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_ITEMS 100

typedef struct {
  int id;
  char *name;
  float price;
} Item;

typedef struct {
  int id;
  char *name;
  float bid;
  int bidder_id;
} Bid;

typedef struct {
  int id;
  char *name;
  bool is_admin;
} User;

Item items[MAX_ITEMS];
Bid bids[MAX_ITEMS];
User users[MAX_ITEMS];

int num_items = 0;
int num_bids = 0;
int num_users = 0;

pthread_mutex_t lock;

void add_item(Item *item) {
  pthread_mutex_lock(&lock);
  items[num_items++] = *item;
  pthread_mutex_unlock(&lock);
}

void add_bid(Bid *bid) {
  pthread_mutex_lock(&lock);
  bids[num_bids++] = *bid;
  pthread_mutex_unlock(&lock);
}

void add_user(User *user) {
  pthread_mutex_lock(&lock);
  users[num_users++] = *user;
  pthread_mutex_unlock(&lock);
}

void print_items() {
  for (int i = 0; i < num_items; i++) {
    printf("Item %d: %s, $%.2f\n", items[i].id, items[i].name, items[i].price);
  }
}

void print_bids() {
  for (int i = 0; i < num_bids; i++) {
    printf("Bid %d: %s, $%.2f, bidder %d\n", bids[i].id, bids[i].name, bids[i].bid, bids[i].bidder_id);
  }
}

void print_users() {
  for (int i = 0; i < num_users; i++) {
    printf("User %d: %s, is_admin: %d\n", users[i].id, users[i].name, users[i].is_admin);
  }
}

int main() {
  pthread_mutex_init(&lock, NULL);

  Item item1 = {1, "iPhone 12", 999.99};
  add_item(&item1);

  Item item2 = {2, "MacBook Air", 1299.99};
  add_item(&item2);

  User user1 = {1, "John Doe", false};
  add_user(&user1);

  User user2 = {2, "Jane Doe", true};
  add_user(&user2);

  Bid bid1 = {1, "iPhone 12", 1000.00, 1};
  add_bid(&bid1);

  Bid bid2 = {2, "MacBook Air", 1300.00, 2};
  add_bid(&bid2);

  print_items();
  print_bids();
  print_users();

  pthread_mutex_destroy(&lock);
  return 0;
}