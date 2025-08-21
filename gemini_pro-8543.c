//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the game board dimensions
#define BOARD_WIDTH  10
#define BOARD_HEIGHT 10

// Define the player and enemy characters
#define PLAYER_CHAR 'P'
#define ENEMY_CHAR 'E'

// Define the wall character
#define WALL_CHAR '#'

// Define the empty space character
#define EMPTY_CHAR ' '

// Define the number of enemies
#define NUM_ENEMIES 5

// Create the game board
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Create the player object
struct player {
    int x;
    int y;
};

// Create the enemy objects
struct enemy {
    int x;
    int y;
};

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (i == 0 || i == BOARD_HEIGHT - 1 || j == 0 || j == BOARD_WIDTH - 1) {
                board[i][j] = WALL_CHAR;
            } else {
                board[i][j] = EMPTY_CHAR;
            }
        }
    }
}

// Initialize the player
void init_player(struct player *player) {
    player->x = BOARD_WIDTH / 2;
    player->y = BOARD_HEIGHT / 2;
}

// Initialize the enemies
void init_enemies(struct enemy *enemies) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % (BOARD_WIDTH - 2) + 1;
        enemies[i].y = rand() % (BOARD_HEIGHT - 2) + 1;
    }
}

// Draw the game board
void draw_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Move the player
void move_player(struct player *player, int dx, int dy) {
    if (board[player->y + dy][player->x + dx] != WALL_CHAR) {
        board[player->y][player->x] = EMPTY_CHAR;
        player->x += dx;
        player->y += dy;
        board[player->y][player->x] = PLAYER_CHAR;
    }
}

// Move the enemies
void move_enemies(struct enemy *enemies) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (board[enemies[i].y + dy][enemies[i].x + dx] != WALL_CHAR) {
            board[enemies[i].y][enemies[i].x] = EMPTY_CHAR;
            enemies[i].x += dx;
            enemies[i].y += dy;
            board[enemies[i].y][enemies[i].x] = ENEMY_CHAR;
        }
    }
}

// Check for collisions
int check_collisions(struct player *player, struct enemy *enemies) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (player->x == enemies[i].x && player->y == enemies[i].y) {
            return 1;
        }
    }
    return 0;
}

// Main game loop
int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Initialize the player
    struct player player;
    init_player(&player);

    // Initialize the enemies
    struct enemy enemies[NUM_ENEMIES];
    init_enemies(enemies);

    // Draw the game board
    draw_board();

    // Main game loop
    while (1) {
        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                move_player(&player, 0, -1);
                break;
            case 'a':
                move_player(&player, -1, 0);
                break;
            case 's':
                move_player(&player, 0, 1);
                break;
            case 'd':
                move_player(&player, 1, 0);
                break;
        }

        // Move the enemies
        move_enemies(enemies);

        // Draw the game board
        draw_board();

        // Check for collisions
        if (check_collisions(&player, enemies)) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}