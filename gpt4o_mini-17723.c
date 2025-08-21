//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLAYERS 10
#define MAX_DATA_SIZE 1000

typedef struct {
    int id;
    char name[50];
    float score;
} Player;

typedef struct {
    int dataPoints[MAX_DATA_SIZE];
    int count;
} DataPool;

Player players[MAX_PLAYERS];
DataPool dataPool;

void initializeGame() {
    dataPool.count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = -1; // Initialize with invalid ID
    }
}

void addPlayer(int id, const char *name) {
    if (id >= 0 && id < MAX_PLAYERS) {
        players[id].id = id;
        strncpy(players[id].name, name, sizeof(players[id].name) - 1);
        players[id].name[sizeof(players[id].name) - 1] = '\0'; // Ensure null-termination
        players[id].score = 0; // Initialize score
        printf("Player %s added with ID %d\n", players[id].name, id);
    } else {
        printf("Invalid player ID!\n");
    }
}

void addDataPoint(int point) {
    if (dataPool.count < MAX_DATA_SIZE) {
        dataPool.dataPoints[dataPool.count++] = point;
        printf("Data point %d added to the pool.\n", point);
    } else {
        printf("Data pool is full!\n");
    }
}

void calculateScores() {
    for (int i = 0; i < dataPool.count; i++) {
        players[i % MAX_PLAYERS].score += dataPool.dataPoints[i]; // Distribute scores among players
    }
}

void displayScores() {
    printf("\n*** Player Scores ***\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].id != -1) {
            printf("Player: %s, ID: %d, Score: %.2f\n", players[i].name, players[i].id, players[i].score);
        }
    }
}

void simulateDataGeneration() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int dataPoint = rand() % 100; // Generate a random data point between 0 and 99
        addDataPoint(dataPoint);
        sleep(1); // Wait for a second before adding the next point
    }
}

int main() {
    printf("Multiplayer Data Mining Game\n");

    // Initialize the game environment
    initializeGame();

    // Adding players
    addPlayer(0, "Alice");
    addPlayer(1, "Bob");
    addPlayer(2, "Charlie");
    addPlayer(3, "Diana");
    addPlayer(4, "Ethan");

    // Simulate data generation
    simulateDataGeneration();

    // Calculate scores based on collected data
    calculateScores();

    // Display the final scores
    displayScores();

    return 0;
}