//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdlib.h>
#include <stdio.h>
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

    // Loop until the game is won or a draw
    while (!gameWon)
    {
        // Get the player's move
        int moveX = rand() % BOARD_SIZE;
        int moveY = rand() % BOARD_SIZE;

        // If the spot is empty, place the player's piece there
        if (board[moveX][moveY] == EMPTY_SPOT)
        {
            board[moveX][moveY] = currentPlayer;

            // Check if the player has won
            gameWon = checkWin(currentPlayer, board);

            // If the player has not won, switch to the next player
            currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the game board
    printBoard(board);

    // Announce the winner
    if (gameWon)
    {
        printf("Congratulations, %d, you won!", currentPlayer);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}

int checkWin(int player, int **board)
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

    return 0;
}

void printBoard(int **board)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }
}