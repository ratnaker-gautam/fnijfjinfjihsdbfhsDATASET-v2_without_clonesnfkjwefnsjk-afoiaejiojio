//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPACE ' '

int main()
{
    // Initialize the board
    char board[BOARD_SIZE][BOARD_SIZE] = { { EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE },
                                 { EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE },
                                 { EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE } };

    // Seed the random number generator
    srand(time(NULL));

    // Make the first move randomly
    int move_row = rand() % BOARD_SIZE;
    int move_col = rand() % BOARD_SIZE;
    board[move_row][move_col] = PLAYER_X;

    // Loop until the game is over
    while (game_over(board) == 0)
    {
        // Get the player's move
        move_row = get_move(board);

        // Make the move
        board[move_row][move_col] = PLAYER_O;
    }

    // Print the winner
    print_winner(board);

    return 0;
}

int game_over(char **board)
{
    // Check if the player has won
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == PLAYER_X)
        {
            return 1;
        }
    }

    // Check if the player has won in a column
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == PLAYER_X)
        {
            return 1;
        }
    }

    // Check if the player has won in a diagonal
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == PLAYER_X)
    {
        return 1;
    }

    // If all of the above conditions are met, the game is over
    return 0;
}

int get_move(char **board)
{
    // Get the player's move
    int move_row = rand() % BOARD_SIZE;
    int move_col = rand() % BOARD_SIZE;

    // If the move is valid, return it
    if (board[move_row][move_col] == EMPTY_SPACE)
    {
        return move_row * BOARD_SIZE + move_col;
    }

    // Otherwise, try again
    return get_move(board);
}

void print_winner(char **board)
{
    // Print the winner
    printf("The winner is: ");

    // Check if the player has won
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == PLAYER_X)
            {
                printf("X");
            }
            else if (board[i][j] == PLAYER_O)
            {
                printf("O");
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}