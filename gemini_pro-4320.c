//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;
int score;

void init_game() {
    // Initialize the map with empty spaces
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }

    // Place the player in the center of the map
    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;

    // Initialize the score to 0
    score = 0;
}

void draw_map() {
    // Clear the screen
    system("clear");

    // Draw the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Draw the player
    map[player_y][player_x] = '@';
}

void move_player(int dx, int dy) {
    // Check if the player is trying to move off the map
    if (player_x + dx < 0 || player_x + dx >= MAP_WIDTH || player_y + dy < 0 || player_y + dy >= MAP_HEIGHT) {
        return;
    }

    // Check if the player is trying to move into a wall
    if (map[player_y + dy][player_x + dx] == '#') {
        return;
    }

    // Move the player
    player_x += dx;
    player_y += dy;
}

void handle_input() {
    // Get the input from the user
    char input = getchar();

    // Handle the input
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
        case 'q':
            exit(0);
            break;
    }
}

void update_game() {
    // Check if the player has reached the exit
    if (map[player_y][player_x] == 'X') {
        printf("You win!\n");
        exit(0);
    }
}

int main() {
    // Initialize the game
    init_game();

    // Draw the map
    draw_map();

    // Start the game loop
    while (1) {
        // Handle the input
        handle_input();

        // Update the game
        update_game();

        // Draw the map
        draw_map();
    }

    return 0;
}