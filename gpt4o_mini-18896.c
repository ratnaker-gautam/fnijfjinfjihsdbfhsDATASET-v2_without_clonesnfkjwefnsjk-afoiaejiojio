//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_PLAYERS 4
#define CARDS_PER_PLAYER 5
#define DECK_SIZE 52

typedef struct {
    int playerID;
    int hand[CARDS_PER_PLAYER];
} Player;

typedef struct {
    Player players[NUM_PLAYERS];
    int deck[DECK_SIZE];
    int topCard;
    pthread_mutex_t lock;
} Game;

void initializeDeck(int *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i] = i; // Assigning unique values to each card
    }
}

void shuffleDeck(int *deck) {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void *playTurn(void *arg) {
    Game *game = (Game *)arg;
    int playerID = game->players[*(int *)(arg + sizeof(Game) - sizeof(int))].playerID;

    // Locking access to the shared game structure
    pthread_mutex_lock(&game->lock);

    printf("Player %d is playing.\n", playerID);

    if (game->topCard < DECK_SIZE) {
        game->players[playerID].hand[0] = game->deck[game->topCard++];
        printf("Player %d draws card %d\n", playerID, game->players[playerID].hand[0]);
    } else {
        printf("No more cards to draw for Player %d\n", playerID);
    }

    pthread_mutex_unlock(&game->lock);
    return NULL;
}

void *dealCards(void *arg) {
    Game *game = (Game *)arg;
    srand(time(NULL));

    initializeDeck(game->deck);
    shuffleDeck(game->deck);

    game->topCard = 0;

    pthread_t playerThreads[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        game->players[i].playerID = i;
        pthread_create(&playerThreads[i], NULL, playTurn, (void *)game);
        sleep(1); // Simulating delay for players to take turns
    }

    // Joining threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(playerThreads[i], NULL);
    }

    return NULL;
}

int main() {
    Game game;
    pthread_t dealer;

    pthread_mutex_init(&game.lock, NULL);
    memset(&game, 0, sizeof(game)); // Initialize game structure

    pthread_create(&dealer, NULL, dealCards, (void *)&game);
    pthread_join(dealer, NULL);

    pthread_mutex_destroy(&game.lock);

    printf("Game over! Thank you for playing.\n");
    return 0;
}