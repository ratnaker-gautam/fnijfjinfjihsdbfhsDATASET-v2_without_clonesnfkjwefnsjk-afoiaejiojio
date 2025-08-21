//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    // Initialize the game state
    int player = PLAYER_X;
    int game_over = 0;

    // Game loop
    while (!game_over)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] != EMPTY_SPACE)
        {
            continue;
        }

        // Make the move
        board[move_x][move_y] = player;

        // Check if the player has won
        if (check_win(board, player))
        {
            game_over = 1;
        }

        // If the player has not won, switch to the next player
        else
        {
            player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Announce the winner
    if (game_over)
    {
        printf("Congratulations! The winner is: %c", player);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE], int player)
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