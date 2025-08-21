//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define ROWS 20
#define COLS 20
#define MAX_PLAYERS 4

// Player struct
typedef struct {
    int id;
    int score;
    int x;
    int y;
    int direction; // 0: up, 1: right, 2: down, 3: left
} Player;

// Game board
char board[ROWS][COLS];

// Players
Player players[MAX_PLAYERS];

// Mutex to protect shared resources
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Function to create a new player
Player* create_player(int id, int x, int y, int direction) {
    Player* player = malloc(sizeof(Player));
    player->id = id;
    player->score = 0;
    player->x = x;
    player->y = y;
    player->direction = direction;
    return player;
}

// Function to move a player in a given direction
void move_player(Player* player) {
    int new_x = player->x;
    int new_y = player->y;

    switch (player->direction) {
        case 0: // up
            new_y--;
            break;
        case 1: // right
            new_x++;
            break;
        case 2: // down
            new_y++;
            break;
        case 3: // left
            new_x--;
            break;
    }

    // Wrap around the edges of the board
    if (new_x < 0) new_x = COLS - 1;
    else if (new_x >= COLS) new_x = 0;
    if (new_y < 0) new_y = ROWS - 1;
    else if (new_y >= ROWS) new_y = 0;

    // Check if the new position is occupied by another player
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].id != player->id && players[i].x == new_x && players[i].y == new_y) {
            // Collision!
            pthread_mutex_lock(&mutex);
            players[i].score--;
            player->score++;
            pthread_mutex_unlock(&mutex);
            return;
        }
    }

    // Move the player to the new position
    pthread_mutex_lock(&mutex);
    board[player->y][player->x] = ' ';
    board[new_y][new_x] = player->id + '0';
    player->x = new_x;
    player->y = new_y;
    pthread_mutex_unlock(&mutex);
}

// Function to run the game loop
void run_game() {
    while (1) {
        // Clear the screen
        system("clear");

        // Print the game board
        print_board();

        // Move all players
        for (int i = 0; i < MAX_PLAYERS; i++) {
            move_player(&players[i]);
        }

        // Sleep for a while
        usleep(100000);
    }
}

// Function to handle player input
void* handle_input(void* arg) {
    Player* player = (Player*)arg;

    while (1) {
        // Get input from the player
        char input = getchar();

        // Update the player's direction based on the input
        switch (input) {
            case 'w':
                player->direction = 0;
                break;
            case 'd':
                player->direction = 1;
                break;
            case 's':
                player->direction = 2;
                break;
            case 'a':
                player->direction = 3;
                break;
        }
    }

    return NULL;
}

int main() {
    // Initialize the game board
    init_board();

    // Create players
    players[0] = *create_player(0, 0, 0, 0);
    players[1] = *create_player(1, COLS - 1, ROWS - 1, 2);
    players[2] = *create_player(2, COLS / 2, ROWS / 2, 1);
    players[3] = *create_player(3, 0, ROWS - 1, 3);

    // Place players on the board
    board[players[0].y][players[0].x] = '0';
    board[players[1].y][players[1].x] = '1';
    board[players[2].y][players[2].x] = '2';
    board[players[3].y][players[3].x] = '3';

    // Create threads to handle player input
    pthread_t input_threads[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&input_threads[i], NULL, handle_input, &players[i]);
    }

    // Run the game loop
    run_game();

    // Join the input threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(input_threads[i], NULL);
    }

    return 0;
}