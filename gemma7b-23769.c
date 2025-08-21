//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};

    int player = 1;
    int move_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until one player wins or it's a draw
    while (!board[0][0] && !board[1][0] && !board[2][0] &&
           !board[0][1] && !board[1][1] && !board[2][1] &&
           !board[0][2] && !board[1][2] && !board[2][2])
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make it
        if (board[move_x][move_y] == 0)
        {
            board[move_x][move_y] = player;
            move_count++;
        }

        // Switch players
        player *= -1;
    }

    // Print the winner or draw message
    if (board[0][0] || board[1][0] || board[2][0] ||
        board[0][1] || board[1][1] || board[2][1] ||
        board[0][2] || board[1][2] || board[2][2])
    {
        printf("The winner is: ");
        printf(board[0][0] ? "Player 1" : "Player 2");
    }
    else
    {
        printf("It's a draw.");
    }

    return 0;
}