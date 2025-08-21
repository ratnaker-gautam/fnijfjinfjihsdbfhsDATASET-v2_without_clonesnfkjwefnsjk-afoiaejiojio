//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];

struct {
    int x;
    int y;
} player;

struct {
    int x;
    int y;
} ai;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Initialize the player and AI
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    ai.x = WIDTH / 2;
    ai.y = 0;

    // Main game loop
    while (1) {
        // Draw the game grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }

        // Get the player's input
        char input = getchar();
        if (input == 'a') {
            player.x--;
        } else if (input == 'd') {
            player.x++;
        }

        // Move the AI
        if (ai.x < player.x) {
            ai.x++;
        } else if (ai.x > player.x) {
            ai.x--;
        }

        // Check for collisions
        if (grid[player.y][player.x] == '|' || grid[player.y][player.x] == '-') {
            printf("You lose!\n");
            break;
        }

        if (grid[ai.y][ai.x] == '|' || grid[ai.y][ai.x] == '-') {
            printf("You win!\n");
            break;
        }

        // Update the game grid
        grid[player.y][player.x] = 'o';
        grid[ai.y][ai.x] = 'X';

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}