//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_LENGTH 256
#define WATERMARK "MyWatermark"

typedef struct {
    char playerName[50];
    int playerID;
    int score;
    pthread_mutex_t mutex;
} Player;

Player players[MAX_PLAYERS];
int playerCount = 0;

void* addPlayer(void* arg) {
    Player* newPlayer = (Player*)arg;
    
    pthread_mutex_lock(&newPlayer->mutex);
    players[playerCount++] = *newPlayer;
    pthread_mutex_unlock(&newPlayer->mutex);
    
    printf("%s has entered the game with Player ID: %d\n", newPlayer->playerName, newPlayer->playerID);
    return NULL;
}

void* playGame(void* arg) {
    Player* player = (Player*)arg;
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3); // Simulating game plays
        pthread_mutex_lock(&player->mutex);
        player->score += rand() % 10;
        printf("%s (ID: %d) scored! Current score: %d\n", player->playerName, player->playerID, player->score);
        pthread_mutex_unlock(&player->mutex);
    }
    return NULL;
}

void* watermarkMessage(void* arg) {
    int playerID = *(int*)arg;
    char message[MAX_LENGTH];
    sprintf(message, "Player ID: %d - Score: %d - Watermark: %s", playerID, players[playerID].score, WATERMARK);

    printf("Watermarking message: '%s'\n", message);
    return NULL;
}

void startGame() {
    pthread_t threads[MAX_PLAYERS];
    // Add players
    for (int i = 0; i < playerCount; i++) {
        pthread_create(&threads[i], NULL, playGame, (void*)&players[i]);
    }
    // Wait for players to finish
    for (int i = 0; i < playerCount; i++) {
        pthread_join(threads[i], NULL);
    }
}

void demonstrateWatermarking() {
    pthread_t watermarkThreads[MAX_PLAYERS];
    // Applying watermarking to each player's score
    for (int i = 0; i < playerCount; i++) {
        pthread_create(&watermarkThreads[i], NULL, watermarkMessage, (void*)&players[i].playerID);
    }
    // Wait for watermark threads to finish
    for (int i = 0; i < playerCount; i++) {
        pthread_join(watermarkThreads[i], NULL);
    }
}

int main() {
    srand(time(NULL));

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        sprintf(players[i].playerName, "Player_%d", i + 1);
        players[i].playerID = i;
        players[i].score = 0;
        pthread_mutex_init(&players[i].mutex, NULL);
    }

    // Add players to the game
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_t p;
        pthread_create(&p, NULL, addPlayer, (void*)&players[i]);
        pthread_join(p, NULL); // Ensure we finish adding players before starting the game
    }

    // Start the game
    startGame();
    
    // Apply Watermark to scores
    demonstrateWatermarking();

    // Print final scores
    printf("\nFinal Scores:\n");
    for (int i = 0; i < playerCount; i++) {
        printf("%s (ID: %d) - Final Score: %d\n", players[i].playerName, players[i].playerID, players[i].score);
        pthread_mutex_destroy(&players[i].mutex);
    }
    
    return 0;
}