//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = { { EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT },
                                 { EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT },
                                 { EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT } };

    int current_player = PLAYER_X;
    int game_won = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or it's a draw
    while (!game_won)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the spot is empty, place the player's mark
        if (board[move_x][move_y] == EMPTY_SPOT)
        {
            board[move_x][move_y] = current_player;

            // Check if the player has won
            game_won = check_win(board, current_player);

            // Switch to the next player
            current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the winning board
    print_board(board);

    // Announce the winner
    printf("The winner is: %d\n", current_player);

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

    // If all spots are taken and there is no winner, it's a draw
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