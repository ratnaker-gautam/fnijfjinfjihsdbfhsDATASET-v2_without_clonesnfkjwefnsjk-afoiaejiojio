//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_ITEMS 10

typedef struct {
    int id;
    char name[32];
    int balance;
} player_t;

typedef struct {
    int id;
    char name[32];
    int price;
} item_t;

player_t players[MAX_PLAYERS];
item_t items[MAX_ITEMS];
int num_players;
int num_items;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void init_auction() {
    num_players = 0;
    num_items = 0;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = -1;
        strcpy(players[i].name, "");
        players[i].balance = 1000;
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = -1;
        strcpy(items[i].name, "");
        items[i].price = 0;
    }
}

int add_player(char *name) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].id == -1) {
            players[i].id = i;
            strcpy(players[i].name, name);
            return i;
        }
    }

    return -1;
}

int add_item(char *name, int price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].id == -1) {
            items[i].id = i;
            strcpy(items[i].name, name);
            items[i].price = price;
            return i;
        }
    }

    return -1;
}

void print_players() {
    printf("Players:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].id != -1) {
            printf("  %d: %s (%d)\n", players[i].id, players[i].name, players[i].balance);
        }
    }
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].id != -1) {
            printf("  %d: %s (%d)\n", items[i].id, items[i].name, items[i].price);
        }
    }
}

int bid(int player_id, int item_id, int price) {
    pthread_mutex_lock(&mutex);

    if (players[player_id].balance < price) {
        pthread_mutex_unlock(&mutex);
        return -1;
    }

    if (items[item_id].price < price) {
        items[item_id].price = price;
        players[player_id].balance -= price;
        pthread_mutex_unlock(&mutex);
        return 0;
    }

    pthread_mutex_unlock(&mutex);
    return -1;
}

int main() {
    init_auction();

    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");

    add_item("Sword", 100);
    add_item("Shield", 50);
    add_item("Potion", 20);

    print_players();
    print_items();

    int winner_id = -1;
    int winner_price = -1;

    while (winner_id == -1) {
        for (int i = 0; i < num_players; i++) {
            printf("%s, it's your turn to bid:\n", players[i].name);

            int item_id;
            int price;

            printf("Enter the item ID: ");
            scanf("%d", &item_id);

            printf("Enter your bid: ");
            scanf("%d", &price);

            if (bid(i, item_id, price) == 0) {
                winner_id = i;
                winner_price = price;
                break;
            }
        }
    }

    printf("The winner is %s with a bid of %d!\n", players[winner_id].name, winner_price);

    return 0;
}