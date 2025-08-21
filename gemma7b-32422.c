//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

int main() {

    // Initialize variables
    int x = 0, y = 0, direction = 1, speed = 1;
    char board[HEIGHT][WIDTH] = {{0}};

    // Draw the initial board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '-';
        }
    }

    // Place the invader
    board[y][x] = 'I';

    // Game loop
    while (!board[y][x] == 'O') {

        // Move the invader
        x += direction * speed;

        // Check if the invader has reached the edge of the board
        if (x < 0 || x >= WIDTH - 1) {
            direction *= -1;
        }

        // Update the board
        board[y][x] = 'I';

        // Draw the board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Pause
        sleep(0.1);
    }

    // Game over
    printf("Game over!");

    return 0;
}