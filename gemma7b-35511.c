//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    int currentPlayer = PLAYER_X;
    int gameWon = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!gameWon)
    {
        // Get the player's move
        int moveX = rand() % BOARD_SIZE;
        int moveY = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[moveX][moveY] != EMPTY_SPOT)
        {
            continue;
        }

        // Make the move
        board[moveX][moveY] = currentPlayer;

        // Check if the player has won
        gameWon = checkWin(board, currentPlayer);

        // Switch to the next player
        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Print the winner
    printf("The winner is: %d", currentPlayer);

    return 0;
}

int checkWin(int **board, int player)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }
    else if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return 1;
    }

    // No winner
    return 0;
}