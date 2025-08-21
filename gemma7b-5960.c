//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5

typedef struct Player {
    char name[20];
    int cards[5][5];
    int score;
} Player;

void generateCards(Player *player) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            player->cards[i][j] = rand() % 25 + 1;
        }
    }
}

int checkBingo(Player *player) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (player->cards[i][j] == player->cards[0][0]) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        generateCards(&players[i]);
    }

    // Play the game
    for (int round = 0; round < 10; round++) {
        // Draw numbers
        int numberDrawn = rand() % 25 + 1;

        // Check if anyone has won
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (checkBingo(&players[i]) && players[i].score == 0) {
                players[i].score = 1;
                printf("%s has won!\n", players[i].name);
            }
        }
    }

    return 0;
}