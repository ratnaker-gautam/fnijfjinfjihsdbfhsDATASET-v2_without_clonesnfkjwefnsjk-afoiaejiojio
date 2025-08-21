//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_PLAYERS 4
#define MAX_BET 100

typedef struct {
    int id;
    int bet;
} Player;

typedef struct {
    Player players[NUM_PLAYERS];
    int pot;
} Game;

Game game;
pthread_mutex_t lock;

void* player_thread(void* arg) {
    Player* player = (Player*)arg;
    srand(time(NULL) ^ (player->id << 16)); // Seed random with unique value
    sleep(rand() % 2); // Simulate the time to think

    player->bet = rand() % (MAX_BET + 1);
    printf("Player %d bets: %d\n", player->id, player->bet);

    pthread_mutex_lock(&lock);
    game.pot += player->bet;
    pthread_mutex_unlock(&lock);

    return NULL;
}

void* dealer_thread(void* arg) {
    sleep(1); // Allow players to place their bets

    pthread_mutex_lock(&lock);
    printf("Total pot: %d\n", game.pot);
    pthread_mutex_unlock(&lock);
    
    int winner_index = rand() % NUM_PLAYERS; // Simple random winner
    printf("Player %d wins the pot!\n", winner_index);
    
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);

    // Initialize game
    game.pot = 0;
    pthread_t players[NUM_PLAYERS];
    Player player_data[NUM_PLAYERS];

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_data[i].id = i;
        pthread_create(&players[i], NULL, player_thread, &player_data[i]);
    }

    // Create dealer thread
    pthread_t dealer;
    pthread_create(&dealer, NULL, dealer_thread, NULL);

    // Wait for player threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Wait for dealer thread to finish
    pthread_join(dealer, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}