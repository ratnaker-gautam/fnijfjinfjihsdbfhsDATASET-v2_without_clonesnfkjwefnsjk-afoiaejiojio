//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Haunted house map
char map[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Player position
int player_x = 5;
int player_y = 5;

// Game state
int game_over = 0;

// Initialize the game
void init_game() {
    // Set the random seed
    srand(time(NULL));

    // Place the player in the center of the map
    player_x = 5;
    player_y = 5;
}

// Draw the game map
void draw_map() {
    // Clear the screen
    system("clear");

    // Draw the map
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Draw the player
    printf("Player: %d, %d\n", player_x, player_y);
}

// Handle player input
void handle_input() {
    // Get the player's input
    char input = getchar();

    // Move the player based on the input
    switch (input) {
        case 'w':
            player_y--;
            break;
        case 's':
            player_y++;
            break;
        case 'a':
            player_x--;
            break;
        case 'd':
            player_x++;
            break;
        case 'q':
            game_over = 1;
            break;
    }
}

// Update the game state
void update_game() {
    // Check if the player has hit a wall
    if (map[player_y][player_x] == '#') {
        printf("You hit a wall!\n");
        game_over = 1;
    }

    // Check if the player has found the exit
    if (player_x == 9 && player_y == 9) {
        printf("You found the exit!\n");
        game_over = 1;
    }
}

// Main game loop
int main() {
    // Initialize the game
    init_game();

    // Game loop
    while (!game_over) {
        // Draw the map
        draw_map();

        // Handle player input
        handle_input();

        // Update the game state
        update_game();
    }

    // Game over
    printf("Game over!\n");

    return 0;
}