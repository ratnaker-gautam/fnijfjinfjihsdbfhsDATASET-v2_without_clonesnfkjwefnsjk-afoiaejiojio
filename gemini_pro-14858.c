//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int main() {
    // Initialize the game state
    int player_x = WIDTH / 2;
    int player_y = HEIGHT / 2;
    int enemy_x = rand() % WIDTH;
    int enemy_y = rand() % HEIGHT;
    int score = 0;

    // Game loop
    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Draw the game state
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == player_x && y == player_y) {
                    printf("@");
                } else if (x == enemy_x && y == enemy_y) {
                    printf("E");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Get the player's input
        char input = getchar();

        // Update the game state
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
        }

        // Check for collision
        if (player_x == enemy_x && player_y == enemy_y) {
            score++;
            enemy_x = rand() % WIDTH;
            enemy_y = rand() % HEIGHT;
        }

        // Check for game over
        if (player_x < 0 || player_x >= WIDTH || player_y < 0 || player_y >= HEIGHT) {
            printf("Game over! Score: %d\n", score);
            break;
        }

        // Print the score
        printf("Score: %d\n", score);
    }

    return 0;
}