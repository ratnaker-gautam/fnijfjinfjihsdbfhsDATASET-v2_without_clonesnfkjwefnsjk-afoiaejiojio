//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    int game_state = 0;
    int player_turn = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (game_state == 0)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == EMPTY_SPACE)
        {
            // Place the player's mark on the board
            board[move_x][move_y] = player_turn;

            // Check if the player has won
            game_state = check_win(board, player_turn);

            // If the player has not won, switch turns
            player_turn = (player_turn == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the winner or draw
    if (game_state == 1)
    {
        printf("Player %c has won!", player_turn);
    }
    else
    {
        printf("It's a draw!");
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

    // If all rows, columns, and diagonals have been checked and there is no winner, return 0
    return 0;
}