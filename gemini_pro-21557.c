//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

// Map tiles
#define TILE_EMPTY ' '
#define TILE_WALL '#'
#define TILE_PLAYER '@'
#define TILE_ENEMY 'E'

// Player movement directions
#define MOVE_UP 'w'
#define MOVE_DOWN 's'
#define MOVE_LEFT 'a'
#define MOVE_RIGHT 'd'

// Game state
#define STATE_PLAYING 0
#define STATE_WIN 1
#define STATE_LOSE 2

// Global variables
char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;
int enemy_x, enemy_y;
int state;

// Function prototypes
void init_game();
void draw_map();
void move_player(char direction);
void move_enemy();
void check_state();

// Main function
int main() {
    init_game();

    while (state == STATE_PLAYING) {
        draw_map();

        char input;
        scanf(" %c", &input);

        move_player(input);
        move_enemy();

        check_state();
    }

    if (state == STATE_WIN) {
        printf("You win!\n");
    } else if (state == STATE_LOSE) {
        printf("You lose!\n");
    }

    return 0;
}

// Initialize the game
void init_game() {
    // Initialize the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = TILE_WALL;
            } else {
                map[i][j] = TILE_EMPTY;
            }
        }
    }

    // Place the player and enemy
    srand(time(NULL));
    player_x = rand() % (MAP_WIDTH - 2) + 1;
    player_y = rand() % (MAP_HEIGHT - 2) + 1;
    map[player_y][player_x] = TILE_PLAYER;

    enemy_x = rand() % (MAP_WIDTH - 2) + 1;
    enemy_y = rand() % (MAP_HEIGHT - 2) + 1;
    map[enemy_y][enemy_x] = TILE_ENEMY;

    // Set the game state to playing
    state = STATE_PLAYING;
}

// Draw the game map
void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Move the player
void move_player(char direction) {
    int new_x, new_y;

    switch (direction) {
        case MOVE_UP:
            new_x = player_x;
            new_y = player_y - 1;
            break;
        case MOVE_DOWN:
            new_x = player_x;
            new_y = player_y + 1;
            break;
        case MOVE_LEFT:
            new_x = player_x - 1;
            new_y = player_y;
            break;
        case MOVE_RIGHT:
            new_x = player_x + 1;
            new_y = player_y;
            break;
    }

    // Check if the new position is valid
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT && map[new_y][new_x] != TILE_WALL) {
        // Move the player
        map[player_y][player_x] = TILE_EMPTY;
        player_x = new_x;
        player_y = new_y;
        map[player_y][player_x] = TILE_PLAYER;
    }
}

// Move the enemy
void move_enemy() {
    int new_x, new_y;
    int dx = player_x - enemy_x;
    int dy = player_y - enemy_y;

    // Check if the enemy is next to the player
    if (abs(dx) <= 1 && abs(dy) <= 1) {
        // Attack the player
        state = STATE_LOSE;
        return;
    }

    // Move towards the player
    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            new_x = enemy_x + 1;
            new_y = enemy_y;
        } else {
            new_x = enemy_x - 1;
            new_y = enemy_y;
        }
    } else {
        if (dy > 0) {
            new_x = enemy_x;
            new_y = enemy_y + 1;
        } else {
            new_x = enemy_x;
            new_y = enemy_y - 1;
        }
    }

    // Check if the new position is valid
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT && map[new_y][new_x] != TILE_WALL) {
        // Move the enemy
        map[enemy_y][enemy_x] = TILE_EMPTY;
        enemy_x = new_x;
        enemy_y = new_y;
        map[enemy_y][enemy_x] = TILE_ENEMY;
    }
}

// Check the game state
void check_state() {
    // Check if the player has reached the exit
    if (player_x == MAP_WIDTH - 2 && player_y == MAP_HEIGHT - 2) {
        state = STATE_WIN;
    }
}