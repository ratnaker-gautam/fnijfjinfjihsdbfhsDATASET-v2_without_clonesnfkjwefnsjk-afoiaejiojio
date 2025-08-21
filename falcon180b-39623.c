//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_ITEMS 20
#define MAX_BIDS 100

typedef struct {
    char name[20];
    int balance;
} player_t;

typedef struct {
    char name[20];
    int price;
    int bidder;
    int bid;
} item_t;

player_t players[MAX_PLAYERS];
item_t items[MAX_ITEMS];
int num_players, num_items;

void init() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].balance = 0;
    }
    num_players = 0;
    num_items = 0;
}

void add_player(char* name) {
    strcpy(players[num_players].name, name);
    players[num_players].balance = 0;
    num_players++;
}

void add_item(char* name, int price) {
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    items[num_items].bidder = -1;
    items[num_items].bid = 0;
    num_items++;
}

void show_players() {
    printf("Players:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: $%d\n", players[i].name, players[i].balance);
    }
}

void show_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%d (bidder: %d, bid: $%d)\n", items[i].name, items[i].price, items[i].bidder, items[i].bid);
    }
}

int main() {
    init();
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");
    add_item("Laptop", 1000);
    add_item("Phone", 500);
    add_item("TV", 2000);
    show_players();
    show_items();
    return 0;
}