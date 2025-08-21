//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define NUM_PLAYERS 2

char grid[ROWS][COLS];
sem_t semaphores[NUM_PLAYERS];

void initialize_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = ' ';
        }
    }
}

void print_grid() {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (!(i == 0 && j == 0) && row+i >= 0 && row+i < ROWS && col+j >= 0 && col+j < COLS) {
                if (grid[row + i][col + j] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid() {
    char new_grid[ROWS][COLS];
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == '*' && (neighbors < 2 || neighbors > 3)) {
                new_grid[i][j] = ' ';
            } else if (grid[i][j] == ' ' && neighbors == 3) {
                new_grid[i][j] = '*';
            } else {
                new_grid[i][j] = grid[i][j];
            }
        }
    }
    
    memcpy(grid, new_grid, sizeof(grid));
}

void* player_input(void* arg) {
    int player_id = *(int*)arg;
    while (1) {
        sem_wait(&semaphores[player_id]);
        printf("Player %d, enter the row and column to toggle (e.g. 5 6) (or -1 -1 to quit): ", player_id + 1);
        int row, col;
        scanf("%d %d", &row, &col);
        if (row == -1 && col == -1) break;
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            grid[row][col] = (grid[row][col] == '*') ? ' ' : '*';
        }
        print_grid();
        sem_post(&semaphores[(player_id + 1) % NUM_PLAYERS]);  // Signal the next player
    }
    return NULL;
}

int main() {
    pthread_t players[NUM_PLAYERS];
    int player_ids[NUM_PLAYERS];

    initialize_grid();
    print_grid();
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_ids[i] = i;
        sem_init(&semaphores[i], 0, (i == 0) ? 1 : 0); // Start with player 1
        pthread_create(&players[i], NULL, player_input, &player_ids[i]);
    }

    while (1) {
        update_grid();
        print_grid();
        usleep(500000); // Delay to control the flow of the game
        sem_post(&semaphores[0]); // Allow the first player to toggle
        sem_wait(&semaphores[1]); // Wait for the second player's turn
    }
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
        sem_destroy(&semaphores[i]);
    }
    
    return 0;
}