//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100
#define MAX_NUMBERS 75

typedef struct {
    int id;
    char name[20];
    int cards[MAX_CARDS];
    int numCards;
} Player;

void initPlayer(Player *player) {
    player->id = rand() % MAX_PLAYERS;
    player->numCards = 0;
}

void generateCard(int *card) {
    int i;
    for (i = 0; i < 5; i++) {
        *card = rand() % MAX_NUMBERS;
        card++;
    }
}

void shuffleDeck(int deck[]) {
    int i, j, temp;
    for (i = 0; i < MAX_NUMBERS; i++) {
        j = rand() % MAX_NUMBERS;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(Player *player, int *deck) {
    int card[5];
    generateCard(card);
    int i;
    for (i = 0; i < 5; i++) {
        player->cards[player->numCards] = card[i];
        player->numCards++;
    }
}

int checkBingo(Player *player) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (player->cards[i] == player->cards[j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    Player players[MAX_PLAYERS];
    int deck[MAX_NUMBERS];
    int i, j;

    // Initialize players
    for (i = 0; i < MAX_PLAYERS; i++) {
        initPlayer(&players[i]);
    }

    // Shuffle deck
    shuffleDeck(deck);

    // Deal cards
    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < 5; j++) {
            dealCard(&players[i], deck);
        }
    }

    // Check for bingos
    int numBingos = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (checkBingo(&players[i])) {
            numBingos++;
        }
    }

    // Print results
    printf("Bingo game complete!\n");
    printf("Number of bingos: %d\n", numBingos);

    return 0;
}