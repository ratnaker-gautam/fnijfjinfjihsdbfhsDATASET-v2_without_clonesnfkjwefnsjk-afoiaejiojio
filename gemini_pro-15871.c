//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

// Game board dimensions
#define BOARD_WIDTH 80
#define BOARD_HEIGHT 25

// Player character
#define PLAYER_CHAR '@'

// Enemy character
#define ENEMY_CHAR 'E'

// Wall character
#define WALL_CHAR '#'

// Number of enemies
#define NUM_ENEMIES 5

// Player's position
int player_x = 40;
int player_y = 12;

// Enemy positions
int enemy_x[NUM_ENEMIES];
int enemy_y[NUM_ENEMIES];

// Game board
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Mutex to protect the game board
pthread_mutex_t board_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to draw the game board
void draw_board() {
    // Lock the mutex
    pthread_mutex_lock(&board_mutex);

    // Clear the screen
    system("clear");

    // Draw the board
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    // Unlock the mutex
    pthread_mutex_unlock(&board_mutex);
}

// Function to move the player
void move_player(int dx, int dy) {
    // Lock the mutex
    pthread_mutex_lock(&board_mutex);

    // Move the player
    player_x += dx;
    player_y += dy;

    // Update the game board
    board[player_y][player_x] = PLAYER_CHAR;

    // Unlock the mutex
    pthread_mutex_unlock(&board_mutex);
}

// Function to move an enemy
void* move_enemy(void* arg) {
    // Get the enemy's index
    int index = *(int*)arg;

    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&board_mutex);

        // Move the enemy
        enemy_x[index] += rand() % 3 - 1;
        enemy_y[index] += rand() % 3 - 1;

        // Update the game board
        board[enemy_y[index]][enemy_x[index]] = ENEMY_CHAR;

        // Unlock the mutex
        pthread_mutex_unlock(&board_mutex);

        // Sleep for a bit
        usleep(100000);
    }

    return NULL;
}

// Main game loop
int main() {
    // Initialize the game board
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemy_x[i] = rand() % BOARD_WIDTH;
        enemy_y[i] = rand() % BOARD_HEIGHT;
    }

    // Create the enemy threads
    pthread_t enemy_threads[NUM_ENEMIES];
    for (int i = 0; i < NUM_ENEMIES; i++) {
        pthread_create(&enemy_threads[i], NULL, move_enemy, (void*)&i);
    }

    // Game loop
    while (1) {
        // Draw the board
        draw_board();

        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }
    }

    // Join the enemy threads
    for (int i = 0; i < NUM_ENEMIES; i++) {
        pthread_join(enemy_threads[i], NULL);
    }

    return 0;
}