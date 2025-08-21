//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define NUM_PLAYERS 4
#define CARDS_IN_HAND 5
#define DECK_SIZE 52

typedef struct {
    int id;
    char hand[CARDS_IN_HAND][3]; // Each card is represented as a string: "KH", "5D"
} Player;

char deck[DECK_SIZE][3];
int currentCardIndex;
pthread_mutex_t deckMutex;

void initializeDeck() {
    const char *suits = "CDHS";
    const char *values = "23456789TJQKA";
    int index = 0;

    for (int suit = 0; suit < 4; suit++) {
        for (int value = 0; value < 13; value++) {
            snprintf(deck[index], sizeof(deck[index]), "%c%c", values[value], suits[suit]);
            index++;
        }
    }

    // Shuffle the deck
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        char temp[3];
        strcpy(temp, deck[i]);
        strcpy(deck[i], deck[r]);
        strcpy(deck[r], temp);
    }

    currentCardIndex = 0;
}

void dealCard(Player *player) {
    pthread_mutex_lock(&deckMutex);
    if (currentCardIndex < DECK_SIZE) {
        strcpy(player->hand[currentCardIndex % CARDS_IN_HAND], deck[currentCardIndex]);
        currentCardIndex++;
    }
    pthread_mutex_unlock(&deckMutex);
}

void* playerThread(void* arg) {
    Player* player = (Player*)arg;

    for (int i = 0; i < CARDS_IN_HAND; i++) {
        dealCard(player);
        usleep(100000); // simulate a delay
    }

    // Simulate playing the hand
    printf("Player %d's hand: ", player->id);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%s ", player->hand[i]);
    }
    printf("\n");

    return NULL;
}

void startGame() {
    srand(time(NULL));
    pthread_t players[NUM_PLAYERS];
    Player playerData[NUM_PLAYERS];

    // Initialize the deck and mutex
    initializeDeck();
    pthread_mutex_init(&deckMutex, NULL);

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerData[i].id = i + 1;
        pthread_create(&players[i], NULL, playerThread, (void*)&playerData[i]);
    }

    // Wait for all players to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Destroy mutex and finalize
    pthread_mutex_destroy(&deckMutex);
}

int main() {
    startGame();
    return 0;
}