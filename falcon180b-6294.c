//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 75
#define MAX_NUMBERS 75

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    int num;
    char called;
} Number;

Number numbers[MAX_NUMBERS];
Player players[MAX_PLAYERS];
int numPlayers;
int numCards;
int numCalled;
int curPlayer;
int gameOver;

void init() {
    srand(time(NULL));
    numPlayers = 1;
    numCards = 0;
    numCalled = 0;
    curPlayer = 0;
    gameOver = 0;
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i].num = i + 1;
        numbers[i].called = 0;
    }
}

void addPlayer() {
    if (numPlayers >= MAX_PLAYERS) {
        printf("Maximum players reached.\n");
        return;
    }
    printf("Enter player name: ");
    scanf("%s", players[numPlayers].name);
    players[numPlayers].score = 0;
    numPlayers++;
}

void startGame() {
    printf("Starting game...\n");
    for (int i = 0; i < numPlayers; i++) {
        players[i].score = 0;
    }
    numCards = 0;
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i].called = 0;
    }
    curPlayer = 0;
    gameOver = 0;
    while (!gameOver) {
        int num = rand() % MAX_NUMBERS + 1;
        if (numCards >= 75) {
            printf("Game over.\n");
            gameOver = 1;
        } else if (num <= MAX_NUMBERS - numCards) {
            numbers[numCards].num = num;
            numbers[numCards].called = 0;
            numCards++;
        }
    }
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %s score: %d\n", players[i].name, players[i].score);
    }
}

void playTurn(int playerNum) {
    printf("Player %s turn.\n", players[playerNum].name);
    int num = rand() % MAX_NUMBERS + 1;
    if (num <= MAX_NUMBERS - numCards) {
        numbers[numCards].num = num;
        numbers[numCards].called = 1;
        numCards++;
        printf("Called number %d.\n", num);
    } else {
        printf("Number already called.\n");
    }
    curPlayer = (curPlayer + 1) % numPlayers;
}

int main() {
    init();
    while (1) {
        printf("1. Add player\n2. Start game\n3. Quit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            addPlayer();
            break;
        case 2:
            startGame();
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}