//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: curious
#include <stdlib.h>
#include <stdio.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 5

int main() {
    // Game Board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 1, 0, 0, 0},
                                {0, 0, 1, 0, 0},
                                {0, 0, 0, 1, 0},
                                {0, 0, 0, 0, 0}};

    // Ball Position
    int ball_x = 2;
    int ball_y = 1;

    // Paddle Position
    int paddle_x = 1;
    int paddle_y = BOARD_SIZE - 1;

    // Game Loop
    while (!board[ball_y][ball_x] && ball_x < BOARD_SIZE - 1) {
        // Ball Movement
        ball_x++;
        ball_y--;

        // Paddle Movement
        if (ball_x - paddle_x >= PADDLE_SIZE) {
            paddle_x++;
        }

        // Draw the Board
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Update the Board
        board[ball_y][ball_x] = 1;
    }

    // Game Over
    printf("Game Over!\n");

    return 0;
}