//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int turn = 0;
    int player1_score = 0;
    int player2_score = 0;

    printf("Welcome to the Quantum Dice Roll Simulator!\n");
    printf("------------------------\n");

    while (player1_score < MAX_SIZE && player2_score < MAX_SIZE)
    {
        int roll = rand() % 6 + 1;
        board[roll][turn] = 1;

        if (turn == 0)
        {
            player1_score += roll;
            printf("Player 1 rolled a %d, and has a total of %d points.\n", roll, player1_score);
        }
        else
        {
            player2_score += roll;
            printf("Player 2 rolled a %d, and has a total of %d points.\n", roll, player2_score);
        }

        turn = (turn + 1) % 2;
    }

    printf("Game Over! Final Score:\n");
    printf("Player 1: %d points\n", player1_score);
    printf("Player 2: %d points\n", player2_score);

    return 0;
}