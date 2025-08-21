//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    int playerId;
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int roundScores[MAX_PLAYERS][MAX_ROUNDS];
bool roundCompleted[MAX_ROUNDS];

pthread_mutex_t mutex;

void* playRound(void* arg) {
    int roundNum = *(int*)arg;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        int score = rand() % 100; // Random score for each player
        pthread_mutex_lock(&mutex);
        roundScores[i][roundNum] = score;
        players[i].score += score;
        pthread_mutex_unlock(&mutex);
        printf("Player %s scored %d in round %d.\n", players[i].name, score, roundNum + 1);
    }

    pthread_mutex_lock(&mutex);
    roundCompleted[roundNum] = true;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void printScores() {
    printf("\nFinal Scores after %d rounds:\n", MAX_ROUNDS);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    srand(time(0));
    pthread_mutex_init(&mutex, NULL);

    printf("Welcome to the Multiplayer Scoring Game!\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, MAX_NAME_LENGTH, stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove trailing newline
        players[i].score = 0;
    }

    pthread_t threads[MAX_ROUNDS];

    for (int roundNum = 0; roundNum < MAX_ROUNDS; roundNum++) {
        roundCompleted[roundNum] = false;
        printf("\nStarting round %d...\n", roundNum + 1);
        pthread_create(&threads[roundNum], NULL, playRound, &roundNum);
    }

    for (int roundNum = 0; roundNum < MAX_ROUNDS; roundNum++) {
        pthread_join(threads[roundNum], NULL);
        printf("Round %d completed!\n", roundNum + 1);
    }

    printScores();

    pthread_mutex_destroy(&mutex);
    return 0;
}