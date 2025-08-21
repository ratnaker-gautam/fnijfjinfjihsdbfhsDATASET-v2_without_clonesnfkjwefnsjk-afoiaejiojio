//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main(void) {
    // Initialize the game board
    char board[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = ' ';
        }
    }

    // Create the player's ship
    int ship_x = WIDTH / 2;
    int ship_y = HEIGHT - 1;
    board[ship_y][ship_x] = '^';

    // Create the invaders
    int num_invaders = 10;
    int invaders_x[num_invaders];
    int invaders_y[num_invaders];
    for (int i = 0; i < num_invaders; i++) {
        invaders_x[i] = rand() % WIDTH;
        invaders_y[i] = rand() % (HEIGHT - 1);
        board[invaders_y[i]][invaders_x[i]] = 'X';
    }

    // Game loop
    while (1) {
        // Handle input
        char input;
        scanf(" %c", &input);

        // Move the player's ship
        switch (input) {
            case 'a':
                if (ship_x > 0) {
                    board[ship_y][ship_x] = ' ';
                    ship_x--;
                    board[ship_y][ship_x] = '^';
                }
                break;
            case 'd':
                if (ship_x < WIDTH - 1) {
                    board[ship_y][ship_x] = ' ';
                    ship_x++;
                    board[ship_y][ship_x] = '^';
                }
                break;
        }

        // Move the invaders
        for (int i = 0; i < num_invaders; i++) {
            if (rand() % 100 < 10) {
                if (invaders_x[i] > 0) {
                    board[invaders_y[i]][invaders_x[i]] = ' ';
                    invaders_x[i]--;
                    board[invaders_y[i]][invaders_x[i]] = 'X';
                }
            } else {
                if (invaders_x[i] < WIDTH - 1) {
                    board[invaders_y[i]][invaders_x[i]] = ' ';
                    invaders_x[i]++;
                    board[invaders_y[i]][invaders_x[i]] = 'X';
                }
            }
        }

        // Check for collisions
        for (int i = 0; i < num_invaders; i++) {
            if (invaders_x[i] == ship_x && invaders_y[i] == ship_y) {
                // The player's ship has been hit!
                printf("Game over!\n");
                return 0;
            }
        }

        // Draw the game board
        printf("\n");
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", board[y][x]);
            }
            printf("\n");
        }
    }

    return 0;
}