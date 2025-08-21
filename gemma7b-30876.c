//Gemma-7B DATASET v1.0 Category: Table Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYER_NUMBER 2

typedef struct Player {
    char name[20];
    int score;
} Player;

void initializePlayers(Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        players[i].score = 0;
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }
}

void playGame(Player *players, int numPlayers) {
    for (int round = 0; round < 3; round++) {
        for (int i = 0; i < numPlayers; i++) {
            printf("%s's turn:", players[i].name);
            int roll = rollDice();
            players[i].score += roll;
            printf("You rolled a %d, and your total score is %d.\n", roll, players[i].score);
        }
        calculateWinner(players, numPlayers);
    }
}

void calculateWinner(Player *players, int numPlayers) {
    int highestScore = 0;
    for (int i = 0; i < numPlayers; i++) {
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
        }
    }
    printf("The winner is: %s with a score of %d.\n", players[highestScore].name, highestScore);
}

int rollDice() {
    return rand() % 6 + 1;
}

int main() {
    Player players[MAX_PLAYER_NUMBER];
    initializePlayers(players, MAX_PLAYER_NUMBER);
    playGame(players, MAX_PLAYER_NUMBER);
    return 0;
}