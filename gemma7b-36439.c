//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int cards[5][5];
    int score;
} Player;

void initializePlayers(Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        strcpy(players[i].name, "");
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                players[i].cards[j][k] = 0;
            }
        }
        players[i].score = 0;
    }
}

void generateBingoCards(Player *players) {
    for (int i = 0; i < MAX_Players; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                players[i].cards[j][k] = rand() % 90 + 1;
            }
        }
    }
}

void checkBingo(Player *players) {
    for (int i = 0; i < MAX_Players; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (players[i].cards[j][k] == players[i].score) {
                    printf("%s has won!", players[i].name);
                    return;
                }
            }
        }
    }
    printf("No winner!");
}

int main() {
    Player players[MAX_Players];
    initializePlayers(players, MAX_Players);
    generateBingoCards(players);
    checkBingo(players);
    return 0;
}