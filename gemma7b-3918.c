//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    // Initialize the game board.
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0}};

    // Place the ball in the center of the board.
    board[2][2] = BALL_SIZE;

    // Game loop.
    while (!board[0][0] || board[BOARD_SIZE - 1][BOARD_SIZE - 1])
    {
        // Get the direction of the ball.
        int direction = rand() % 4;

        // Move the ball.
        switch (direction)
        {
            case 0:
                board[board[2][2] - 1][2] = BALL_SIZE;
                break;
            case 1:
                board[2][board[2][2] + 1] = BALL_SIZE;
                break;
            case 2:
                board[board[2][2] + 1][2] = BALL_SIZE;
                break;
            case 3:
                board[2][board[2][2] - 1] = BALL_SIZE;
                break;
        }

        // Check if the ball has hit a wall.
        if (board[board[2][2]][0] == BALL_SIZE || board[board[2][2]][BOARD_SIZE - 1] == BALL_SIZE)
        {
            board[board[2][2]][2] = 0;
        }

        // Check if the ball has reached the goal.
        if (board[0][board[2][2]] == BALL_SIZE || board[BOARD_SIZE - 1][board[2][2]] == BALL_SIZE)
        {
            board[board[2][2]][2] = 0;
        }
    }

    // Print the game board.
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}