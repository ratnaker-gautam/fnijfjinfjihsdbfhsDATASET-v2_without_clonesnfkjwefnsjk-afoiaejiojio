//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0}};

    int player_1_wins = 0;
    int player_2_wins = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!player_1_wins && !player_2_wins)
    {
        // Get the player's move
        int move = rand() % BOARD_SIZE * BOARD_SIZE;

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == 0)
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = 1;

            // Check if the player has won
            if (check_win(board, 1))
            {
                player_1_wins = 1;
            }
            else if (check_win(board, 2))
            {
                player_2_wins = 1;
            }
        }
    }

    // Print the final board
    print_board(board);

    // Print the winner
    if (player_1_wins)
    {
        printf("Player 1 won!\n");
    }
    else if (player_2_wins)
    {
        printf("Player 2 won!\n");
    }
    else
    {
        printf("It's a draw!\n");
    }

    return 0;
}

int check_win(int **board, int player)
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