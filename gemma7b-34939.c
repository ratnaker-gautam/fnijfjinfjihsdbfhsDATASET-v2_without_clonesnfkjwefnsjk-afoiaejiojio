//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 0
#define PLAYER_O 1

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                 {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                 {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    int player = PLAYER_X;
    int game_over = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until someone wins or it's a draw
    while (!game_over)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make it
        if (board[move_x][move_y] == EMPTY_SPOT)
        {
            board[move_x][move_y] = player;
            player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }

        // Check if the player has won or if it's a draw
        game_over = check_win(board, player) || is_draw(board);
    }

    // Print the final board
    print_board(board);

    // Announce the winner or draw
    if (game_over)
    {
        printf("The winner is: ");
        printf(player == PLAYER_X ? "Player X" : "Player O");
    }
    else
    {
        printf("It's a draw.");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return 1;
    }

    // If there has not been a win, return 0
    return 0;
}

int is_draw(int **board)
{
    // If all spots are filled and there has not been a win, it's a draw
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            if (board[r][c] == EMPTY_SPOT)
            {
                return 0;
            }
        }
    }

    return 1;
}

void print_board(int **board)
{
    // Print the board
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            printf("%d ", board[r][c]);
        }

        printf("\n");
    }
}