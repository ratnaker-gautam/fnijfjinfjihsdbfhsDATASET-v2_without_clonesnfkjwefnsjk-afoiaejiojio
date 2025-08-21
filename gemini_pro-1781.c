//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define MAX_ITEMS 10

typedef struct {
  int player_id;
  char player_name[20];
  int player_balance;
} player_t;

typedef struct {
  int item_id;
  char item_name[50];
  int item_price;
} item_t;

typedef struct {
  int auction_id;
  int item_id;
  int current_bid;
  int highest_bidder_id;
} auction_t;

player_t players[MAX_PLAYERS];
item_t items[MAX_ITEMS];
auction_t auctions[MAX_ITEMS];

int num_players = 0;
int num_items = 0;
int num_auctions = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void print_players() {
  for (int i = 0; i < num_players; i++) {
    printf("Player %d: %s (%d)\n", players[i].player_id, players[i].player_name, players[i].player_balance);
  }
}

void print_items() {
  for (int i = 0; i < num_items; i++) {
    printf("Item %d: %s (%d)\n", items[i].item_id, items[i].item_name, items[i].item_price);
  }
}

void print_auctions() {
  for (int i = 0; i < num_auctions; i++) {
    printf("Auction %d: Item %d, Current bid: %d, Highest bidder: %d\n", auctions[i].auction_id, auctions[i].item_id, auctions[i].current_bid, auctions[i].highest_bidder_id);
  }
}

void add_player(int player_id, char *player_name, int player_balance) {
  pthread_mutex_lock(&lock);
  players[num_players].player_id = player_id;
  strcpy(players[num_players].player_name, player_name);
  players[num_players].player_balance = player_balance;
  num_players++;
  pthread_mutex_unlock(&lock);
}

void add_item(int item_id, char *item_name, int item_price) {
  pthread_mutex_lock(&lock);
  items[num_items].item_id = item_id;
  strcpy(items[num_items].item_name, item_name);
  items[num_items].item_price = item_price;
  num_items++;
  pthread_mutex_unlock(&lock);
}

void add_auction(int auction_id, int item_id) {
  pthread_mutex_lock(&lock);
  auctions[num_auctions].auction_id = auction_id;
  auctions[num_auctions].item_id = item_id;
  auctions[num_auctions].current_bid = items[item_id].item_price;
  auctions[num_auctions].highest_bidder_id = -1;
  num_auctions++;
  pthread_mutex_unlock(&lock);
}

void bid(int player_id, int auction_id, int bid_amount) {
  pthread_mutex_lock(&lock);
  if (bid_amount > auctions[auction_id].current_bid && bid_amount <= players[player_id].player_balance) {
    auctions[auction_id].current_bid = bid_amount;
    auctions[auction_id].highest_bidder_id = player_id;
  }
  pthread_mutex_unlock(&lock);
}

void end_auction(int auction_id) {
  pthread_mutex_lock(&lock);
  if (auctions[auction_id].highest_bidder_id != -1) {
    players[auctions[auction_id].highest_bidder_id].player_balance -= auctions[auction_id].current_bid;
  }
  pthread_mutex_unlock(&lock);
}

int main() {
  // Initialize the players
  add_player(1, "John", 100);
  add_player(2, "Mary", 150);
  add_player(3, "Bob", 200);
  add_player(4, "Alice", 250);
  add_player(5, "Tom", 300);

  // Initialize the items
  add_item(1, "iPhone", 1000);
  add_item(2, "iPad", 800);
  add_item(3, "MacBook", 1200);
  add_item(4, "Apple Watch", 500);
  add_item(5, "AirPods", 200);
  add_item(6, "Apple TV", 150);
  add_item(7, "HomePod", 300);
  add_item(8, "iMac", 1800);
  add_item(9, "Mac Pro", 2500);
  add_item(10, "Apple Pencil", 100);

  // Initialize the auctions
  add_auction(1, 1);
  add_auction(2, 2);
  add_auction(3, 3);
  add_auction(4, 4);
  add_auction(5, 5);

  // Run the auction
  while (1) {
    // Print the current state of the auction
    print_players();
    print_items();
    print_auctions();

    // Get input from the players
    for (int i = 0; i < num_players; i++) {
      int auction_id;
      int bid_amount;
      printf("Player %d, enter the auction ID and bid amount: ", players[i].player_id);
      scanf("%d %d", &auction_id, &bid_amount);
      bid(i, auction_id, bid_amount);
    }

    // End the auctions
    for (int i = 0; i < num_auctions; i++) {
      end_auction(i);
    }

    // Check if all auctions have ended
    int all_auctions_ended = 1;
    for (int i = 0; i < num_auctions; i++) {
      if (auctions[i].highest_bidder_id == -1) {
        all_auctions_ended = 0;
        break;
      }
    }

    // If all auctions have ended, print the winners
    if (all_auctions_ended) {
      printf("All auctions have ended!\n");
      for (int i = 0; i < num_auctions; i++) {
        if (auctions[i].highest_bidder_id != -1) {
          printf("Player %d won item %d for %d\n", auctions[i].highest_bidder_id, auctions[i].item_id, auctions[i].current_bid);
        }
      }
    }
  }

  return 0;
}