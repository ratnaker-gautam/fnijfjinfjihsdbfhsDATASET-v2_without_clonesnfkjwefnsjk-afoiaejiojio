//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to clear the screen
void clear_screen() {
    printf("\033[2J");
    printf("\033[H");
}

// Function to draw the player
void draw_player(int x, int y) {
    printf("\033[%d;%dH@", y + 1, x + 1);
}

// Function to draw the enemy
void draw_enemy(int x, int y) {
    printf("\033[%d;%dH#", y + 1, x + 1);
}

// Function to check if the player has collided with the enemy
int player_collision(int player_x, int player_y, int enemy_x, int enemy_y) {
    return player_x == enemy_x && player_y == enemy_y;
}

// Main game loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Set the initial player and enemy positions
    int player_x = 10;
    int player_y = 10;
    int enemy_x = random_range(0, 20);
    int enemy_y = random_range(0, 20);

    // Game loop
    while (1) {
        // Clear the screen
        clear_screen();

        // Draw the player
        draw_player(player_x, player_y);

        // Draw the enemy
        draw_enemy(enemy_x, enemy_y);

        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                player_y--;
                break;
            case 'a':
                player_x--;
                break;
            case 's':
                player_y++;
                break;
            case 'd':
                player_x++;
                break;
        }

        // Check if the player has collided with the enemy
        if (player_collision(player_x, player_y, enemy_x, enemy_y)) {
            // Game Over
            printf("Game Over!");
            break;
        }

        // Move the enemy
        enemy_x = random_range(0, 20);
        enemy_y = random_range(0, 20);
    }

    return 0;
}