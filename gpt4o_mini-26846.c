//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 10
#define ITEM_NAME_SIZE 50
#define NAME_SIZE 30
#define MAX_BID 100000

typedef struct {
    char item_name[ITEM_NAME_SIZE];
    float current_bid;
    char current_bidder[NAME_SIZE];
    int active;
    pthread_mutex_t lock;
} Auction;

typedef struct {
    Auction *auction;
    char player_name[NAME_SIZE];
} Player;

void* place_bid(void* arg) {
    Player *player = (Player*)arg;
    float bid;

    while (player->auction->active) {
        printf("\n%s, enter your bid (current highest: %.2f) or -1 to exit: ", player->player_name, player->auction->current_bid);
        scanf("%f", &bid);

        if (bid == -1) {
            printf("%s has exited the auction.\n", player->player_name);
            player->auction->active = 0;
            break;
        }

        pthread_mutex_lock(&player->auction->lock);
        if (bid > player->auction->current_bid) {
            player->auction->current_bid = bid;
            strcpy(player->auction->current_bidder, player->player_name);
            printf("%s placed a new bid: %.2f\n", player->player_name, bid);
        } else {
            printf("Bid too low. Please enter a higher bid.\n");
        }
        pthread_mutex_unlock(&player->auction->lock);
    }

    return NULL;
}

int main() {
    Auction auction;
    auction.active = 1;
    auction.current_bid = 0.0;
    strcpy(auction.item_name, "Antique Vase");
    pthread_mutex_init(&auction.lock, NULL);

    Player players[MAX_PLAYERS];
    pthread_t threads[MAX_PLAYERS];
    int player_count = 0;

    printf("Welcome to the Digital Auction for '%s'\n", auction.item_name);
    printf("The auction is starting!\n");

    while (player_count < MAX_PLAYERS) {
        printf("Enter player name (or type 'exit' to finish): ");
        scanf("%s", players[player_count].player_name);

        if (strcmp(players[player_count].player_name, "exit") == 0) {
            break;
        }

        players[player_count].auction = &auction;
        pthread_create(&threads[player_count], NULL, place_bid, (void*)&players[player_count]);
        player_count++;
    }

    for(int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nThe auction has ended.\n");
    printf("Final item: %s\n", auction.item_name);
    printf("Final bid: %.2f by %s\n", auction.current_bid, auction.current_bidder);

    pthread_mutex_destroy(&auction.lock);
    return 0;
}