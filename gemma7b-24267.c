//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

int main() {

    int x, y, score = 0, game_over = 0;
    char board[HEIGHT][WIDTH] = {{0}};

    // Initialize the board
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            board[y][x] = '#';
        }
    }

    // Place the invader
    board[1][3] = 'I';

    // Game loop
    while (!game_over) {

        // Draw the board
        for (x = 0; x < WIDTH; x++) {
            for (y = 0; y < HEIGHT; y++) {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        // Move the invader
        int direction = rand() % 2;
        switch (direction) {
            case 0:
                board[0][x] = 'I';
                break;
            case 1:
                board[0][x + 1] = 'I';
                break;
        }

        // Check if the invader has reached the edge of the board
        if (board[0][x] == 'I' || board[0][x + 1] == 'I') {
            game_over = 1;
        }

        // Increment the score if the invader reaches the end of the board
        if (board[0][x] == 'I') {
            score++;
        }

        // Sleep for a while
        sleep(1);
    }

    // Game over screen
    printf("Game over! Your score is: %d", score);

    return 0;
}