//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    int player = 1;
    int game_over = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until game over or a draw
    while (!game_over)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the spot is empty, place the player's mark
        if (board[move_x][move_y] == EMPTY_SPOT)
        {
            board[move_x][move_y] = player;
        }

        // Check if the player has won or there has been a draw
        game_over = check_win(board, player) || draw(board);

        // Switch to the next player
        player = (player == 1) ? 2 : 1;
    }

    // Print the game board
    print_board(board);

    // Announce the winner or draw
    if (game_over)
    {
        printf("Winner: %d\n", board[0][0]);
    }
    else
    {
        printf("Draw\n");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return 1;
    }

    // No win, so return 0
    return 0;
}

int draw(int **board)
{
    // Check if all spots are filled
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == EMPTY_SPOT)
            {
                return 0;
            }
        }
    }

    // All spots are filled, so return 1
    return 1;
}

void print_board(int **board)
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