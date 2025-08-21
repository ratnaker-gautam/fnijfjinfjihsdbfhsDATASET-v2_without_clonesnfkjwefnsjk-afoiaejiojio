//Falcon-180B DATASET v1.0 Category: Error handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 100
#define INITIAL_ROUNDS 5
#define MIN_ROUNDS 3
#define MAX_ROUNDS 10
#define MAX_NAME_LENGTH 30
#define MAX_MESSAGE_LENGTH 80

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int numPlayers;
    int numRounds;
    bool gameOver;
} Game;

void initializeGame(Game* game) {
    game->numPlayers = 0;
    game->numRounds = INITIAL_ROUNDS;
    game->gameOver = false;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(game->players[i].name, "");
        game->players[i].score = 0;
    }
}

void addPlayer(Game* game, char* name) {
    if (game->numPlayers >= MAX_PLAYERS) {
        printf("Error: Maximum number of players reached.\n");
        return;
    }
    strcpy(game->players[game->numPlayers].name, name);
    game->numPlayers++;
}

void startGame(Game* game) {
    srand(time(NULL));
    game->gameOver = false;
    for (int i = 0; i < game->numPlayers; i++) {
        game->players[i].score = 0;
    }
    for (int i = 0; i < game->numRounds; i++) {
        int roundWinner = rand() % game->numPlayers;
        game->players[roundWinner].score++;
    }
    printf("Game started with %d rounds.\n", game->numRounds);
}

void playRound(Game* game) {
    if (game->gameOver) {
        printf("Error: Game already over.\n");
        return;
    }
    if (game->numRounds <= MIN_ROUNDS) {
        printf("Error: Cannot reduce number of rounds below %d.\n", MIN_ROUNDS);
        return;
    }
    int numRounds = rand() % (game->numRounds - MIN_ROUNDS + 1) + MIN_ROUNDS;
    game->numRounds = numRounds;
    printf("Number of rounds reduced to %d.\n", numRounds);
}

void endGame(Game* game) {
    game->gameOver = true;
    int maxScore = 0;
    for (int i = 0; i < game->numPlayers; i++) {
        if (game->players[i].score > maxScore) {
            maxScore = game->players[i].score;
        }
    }
    printf("Game over! Player with highest score: %s (%d points)\n", game->players[0].name, maxScore);
}

void sendMessage(Game* game, char* message) {
    if (strlen(message) > MAX_MESSAGE_LENGTH) {
        printf("Error: Message too long.\n");
        return;
    }
    printf("%s: %s\n", game->players[0].name, message);
}

int main() {
    Game game;
    initializeGame(&game);
    addPlayer(&game, "John");
    addPlayer(&game, "Jane");
    startGame(&game);
    playRound(&game);
    endGame(&game);
    sendMessage(&game, "Thanks for playing!");
    return 0;
}