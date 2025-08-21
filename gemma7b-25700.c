//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: shape shifting
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CELL 0
#define PLAYER_CELL 1
#define AI_CELL 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                               {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                               {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL}};

    int player_turn = 1;
    int game_over = 0;

    // Seed the random number generator
    srand(time(NULL));

    // AI move generator
    int ai_move_x = rand() % BOARD_SIZE;
    int ai_move_y = rand() % BOARD_SIZE;

    // Game loop
    while (!game_over)
    {
        // Get the player's move
        int move_x;
        int move_y;

        // Place the player's mark on the board
        board[move_x][move_y] = PLAYER_CELL;

        // Check if the player has won or if the game is over
        game_over = check_win(board, player_turn) || board[move_x][move_y] == AI_CELL;

        // If the player has not won, make the AI's move
        if (!game_over)
        {
            board[ai_move_x][ai_move_y] = AI_CELL;
            ai_move_x = rand() % BOARD_SIZE;
            ai_move_y = rand() % BOARD_SIZE;
        }

        // Print the board
        print_board(board);

        // Switch turns
        player_turn *= -1;
    }

    // Game over message
    printf("Game over!\n");

    return 0;
}

int check_win(int **board, int player_turn)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player_turn && board[1][i] == player_turn && board[2][i] == player_turn)
        {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == player_turn && board[i][1] == player_turn && board[i][2] == player_turn)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player_turn && board[1][1] == player_turn && board[2][2] == player_turn)
    {
        return 1;
    }

    // If all cells are occupied and there has not been a win, the game is over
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