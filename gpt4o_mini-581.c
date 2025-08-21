//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20
#define MAX_GAMES 10

typedef struct {
    char playerName[MAX_NAME_LENGTH];
    int playerID;
    int score;
} Player;

typedef struct {
    int gameID;
    int playerCount;
    Player players[MAX_PLAYERS];
    pthread_mutex_t mutex;
} Game;

Game games[MAX_GAMES];
int gameCount = 0;

void initializeGame(Game *game, int gameID) {
    game->gameID = gameID;
    game->playerCount = 0;
    pthread_mutex_init(&game->mutex, NULL);
}

void *playGame(void *arg) {
    Game *game = (Game *)arg;
    Player *currentPlayer = &game->players[game->playerCount - 1];

    // Simulate some gameplay and score calculation
    sleep(1);
    currentPlayer->score += rand() % 10;

    printf("%s has finished their turn! Current score: %d\n", currentPlayer->playerName, currentPlayer->score);
    pthread_exit(NULL);
}

void joinGame(char *name, int gameID) {
    pthread_mutex_lock(&games[gameID].mutex);

    Game *game = &games[gameID];
    if (game->playerCount < MAX_PLAYERS) {
        Player newPlayer;
        strcpy(newPlayer.playerName, name);
        newPlayer.playerID = game->playerCount + 1;
        newPlayer.score = 0;

        game->players[game->playerCount++] = newPlayer;
        
        printf("%s has joined Game %d!\n", newPlayer.playerName, gameID);
        
        pthread_mutex_unlock(&games[gameID].mutex);

        pthread_t playerThread;
        pthread_create(&playerThread, NULL, playGame, game);
        pthread_detach(playerThread);
    } else {
        printf("Game %d is full! Cannot join.\n", gameID);
        pthread_mutex_unlock(&games[gameID].mutex);
    }
}

void displayGameScores(int gameID) {
    pthread_mutex_lock(&games[gameID].mutex);

    Game *game = &games[gameID];
    printf("Scores for Game %d:\n", gameID);
    for (int i = 0; i < game->playerCount; i++) {
        printf("%s (ID: %d) - Score: %d\n", game->players[i].playerName, game->players[i].playerID, game->players[i].score);
    }

    pthread_mutex_unlock(&games[gameID].mutex);
}

int main() {
    srand(time(NULL));
    
    // Initialize games
    for (int i = 0; i < MAX_GAMES; i++) {
        initializeGame(&games[i], i);
    }
    
    // Experimental game joining
    joinGame("Alice", 0);
    joinGame("Bob", 0);
    joinGame("Charlie", 0);
    joinGame("Diana", 0); // This should succeed
    joinGame("Eve", 0); // This should fail - game is full

    sleep(5); // Wait for all players to finish their turns
    displayGameScores(0);
    
    return 0;
}