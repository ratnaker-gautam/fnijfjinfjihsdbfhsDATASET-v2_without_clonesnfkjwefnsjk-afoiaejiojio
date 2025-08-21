//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '},
 {' ', ' ', ' '},
 {' ', ' ', ' '}};

int main()
{
    int player = 1;
    int move_count = 0;
    char symbol = 'X';

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or there is a draw
    while (!winner() && move_count < 9)
    {
        // Get the move
        int move = rand() % 9;

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == ' ')
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = symbol;
            move_count++;
        }

        // Switch player
        player *= -1;
    }

    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Print the winner or draw message
    if (winner())
    {
        printf("Winner: %c!\n", symbol);
    }
    else
    {
        printf("Draw!\n");
    }

    return 0;
}

int winner()
{
    // Check for rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != ' ')
        {
            return 1;
        }
    }

    // Check for columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != ' ')
        {
            return 1;
        }
    }

    // Check for diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != ' ')
    {
        return 1;
    }

    // If there has not been a winner, return 0
    return 0;
}