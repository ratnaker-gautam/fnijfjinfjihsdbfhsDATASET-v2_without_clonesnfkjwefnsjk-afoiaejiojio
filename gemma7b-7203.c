//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

    // Initialize the player's move
    int player_move = PLAYER_X;

    // Play the game until one player wins or it's a draw
    while (!board[BOARD_SIZE - 1][BOARD_SIZE - 1] && player_move == PLAYER_X)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make it
        if (board[move_x][move_y] == 0)
        {
            board[move_x][move_y] = player_move;
            player_move = PLAYER_O;
        }
    }

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Check if the player won or it's a draw
    if (board[BOARD_SIZE - 1][BOARD_SIZE - 1] == PLAYER_X)
    {
        printf("Player X won!");
    }
    else if (board[BOARD_SIZE - 1][BOARD_SIZE - 1] == PLAYER_O)
    {
        printf("Player O won!");
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}