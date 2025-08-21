//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// define the map size
#define MAP_WIDTH 20
#define MAP_HEIGHT 15

// define the player and enemy types
#define PLAYER_TYPE 'P'
#define ENEMY_TYPE 'E'

// define the wall and empty space types
#define WALL_TYPE '#'
#define EMPTY_SPACE_TYPE '.'

// define the movement directions
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// define the game states
#define GAME_STATE_RUNNING 0
#define GAME_STATE_PLAYER_WON 1
#define GAME_STATE_ENEMY_WON 2

// create the map
char map[MAP_HEIGHT][MAP_WIDTH];

// create the player and enemy positions
int player_x, player_y;
int enemy_x, enemy_y;

// create the game state
int game_state;

// initialize the game
void init_game() {
    // initialize the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                // set the edges of the map to walls
                map[i][j] = WALL_TYPE;
            } else {
                // set the rest of the map to empty space
                map[i][j] = EMPTY_SPACE_TYPE;
            }
        }
    }

    // place the player in the center of the map
    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;

    // place the enemy in a random location on the map
    srand(time(NULL));
    enemy_x = rand() % (MAP_WIDTH - 2) + 1;
    enemy_y = rand() % (MAP_HEIGHT - 2) + 1;

    // set the game state to running
    game_state = GAME_STATE_RUNNING;
}

// draw the game map
void draw_map() {
    // clear the screen
    system("clear");

    // print the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// move the player
void move_player(int direction) {
    // get the new player position
    int new_player_x = player_x;
    int new_player_y = player_y;

    switch (direction) {
        case UP:
            new_player_y--;
            break;
        case DOWN:
            new_player_y++;
            break;
        case LEFT:
            new_player_x--;
            break;
        case RIGHT:
            new_player_x++;
            break;
    }

    // check if the new player position is valid
    if (map[new_player_y][new_player_x] != WALL_TYPE) {
        // move the player to the new position
        map[player_y][player_x] = EMPTY_SPACE_TYPE;
        player_x = new_player_x;
        player_y = new_player_y;
        map[player_y][player_x] = PLAYER_TYPE;
    }
}

// move the enemy
void move_enemy() {
    // get the difference between the player and enemy positions
    int dx = player_x - enemy_x;
    int dy = player_y - enemy_y;

    // move the enemy towards the player
    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            move_enemy(LEFT);
        } else {
            move_enemy(RIGHT);
        }
    } else {
        if (dy > 0) {
            move_enemy(UP);
        } else {
            move_enemy(DOWN);
        }
    }
}

// check for collisions
void check_collisions() {
    // check if the player and enemy have collided
    if (player_x == enemy_x && player_y == enemy_y) {
        // the player has been caught by the enemy
        game_state = GAME_STATE_ENEMY_WON;
    }
}

// update the game state
void update_game_state() {
    // check if the player has won
    if (player_x == MAP_WIDTH - 2 && player_y == MAP_HEIGHT - 2) {
        game_state = GAME_STATE_PLAYER_WON;
    }

    // check if the enemy has won
    if (game_state == GAME_STATE_RUNNING) {
        check_collisions();
    }
}

// get the player input
int get_player_input() {
    // get the player input
    int input = getchar();

    // convert the input to a direction
    switch (input) {
        case 'w':
            return UP;
        case 's':
            return DOWN;
        case 'a':
            return LEFT;
        case 'd':
            return RIGHT;
    }

    // return a default value if the input is invalid
    return -1;
}

// main game loop
int main() {
    // initialize the game
    init_game();

    // main game loop
    while (game_state == GAME_STATE_RUNNING) {
        // draw the game map
        draw_map();

        // get the player input
        int direction = get_player_input();

        // move the player
        move_player(direction);

        // move the enemy
        move_enemy();

        // update the game state
        update_game_state();
    }

    // draw the game map
    draw_map();

    // print the game over message
    if (game_state == GAME_STATE_PLAYER_WON) {
        printf("You win!\n");
    } else if (game_state == GAME_STATE_ENEMY_WON) {
        printf("You lose!\n");
    }

    return 0;
}