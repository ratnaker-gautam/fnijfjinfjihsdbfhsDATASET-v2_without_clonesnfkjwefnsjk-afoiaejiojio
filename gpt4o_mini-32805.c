//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define SIZE 10  // Size of the grid
#define MAX_PLAYERS 3  // Maximum number of players

char grid[SIZE][SIZE];
pthread_mutex_t lock;

// Function declarations
void initializeGrid();
void printGrid();
bool percolates();
void *playerAction(void *playerId);
void updateGrid(int x, int y, char block);

int main() {
    pthread_t players[MAX_PLAYERS];
    int playerIds[MAX_PLAYERS];

    // Initialize grid and mutex
    initializeGrid();
    pthread_mutex_init(&lock, NULL);

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        playerIds[i] = i + 1;
        pthread_create(&players[i], NULL, playerAction, (void *)&playerIds[i]);
    }

    // Join player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&lock);
    return 0;
}

// Function to initialize the grid
void initializeGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

// Function to print the grid
void printGrid() {
    pthread_mutex_lock(&lock);
    printf("\nGrid Status:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&lock);
}

// Function to check if the grid percolates (this is a simplified version)
bool percolates() {
    for (int j = 0; j < SIZE; j++) {
        if (grid[SIZE - 1][j] == '#') {
            return true;
        }
    }
    return false;
}

// Function to handle actions from each player
void *playerAction(void *playerId) {
    int id = *(int *)playerId;
    int x, y;

    while (true) {
        printGrid();
        printf("Player %d, enter the coordinates to place a block (x y) or -1 -1 to exit: ", id);
        scanf("%d %d", &x, &y);

        if (x == -1 && y == -1) {
            printf("Player %d exiting.\n", id);
            break;
        }

        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && grid[x][y] == '.') {
            updateGrid(x, y, '#');
            if (percolates()) {
                printf("Player %d has caused the grid to percolate!\n", id);
                break;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return NULL;
}

// Function to update the grid with a block
void updateGrid(int x, int y, char block) {
    pthread_mutex_lock(&lock);
    grid[x][y] = block;
    pthread_mutex_unlock(&lock);
}