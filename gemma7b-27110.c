//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_SIZE 9

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                              {0, 0, 0},
                              {0, 0, 0}};

int main()
{
    int player = 1, i, j, move, win = 0;
    char mark;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Play the game until someone wins or it's a draw
    while (!win && move < MOVE_SIZE)
    {
        // Get the player's move
        move = rand() % MOVE_SIZE;

        // Check if the move is valid
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == 0)
        {
            // Make the move
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

            // Check if the player has won
            win = check_win(player);

            // If the player has not won, switch turns
            if (!win)
            {
                player = (player == 1) ? 2 : 1;
            }
        }
    }

    // Print the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            printf("%c ", board[i][j] == 0 ? ' ' : board[i][j] == 1 ? 'X' : 'O');
        }
        printf("\n");
    }

    // Print the winner or draw message
    if (win)
    {
        printf("Winner: Player %d\n", player);
    }
    else
    {
        printf("Draw\n");
    }

    return 0;
}

int check_win(int player)
{
    // Check the rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }
    }

    // Check the columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
        {
            return 1;
        }
    }

    // Check the diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }
    else if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return 1;
    }

    // If there has not been a win, return 0
    return 0;
}