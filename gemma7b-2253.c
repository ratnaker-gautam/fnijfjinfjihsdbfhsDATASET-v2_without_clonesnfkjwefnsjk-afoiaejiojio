//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdlib.h>
#include <time.h>

int main()
{
    char board[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    char player = 'X';
    int game_status = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Make the computer move randomly
    int move_row = rand() % 3;
    int move_col = rand() % 3;

    // Place the computer's mark on the board
    board[move_row][move_col] = 'O';

    // Check if the computer has won
    if (board[move_row][0] == 'O' && board[move_row][1] == 'O' && board[move_row][2] == 'O')
    {
        game_status = 1;
    }
    else if (board[0][move_col] == 'O' && board[1][move_col] == 'O' && board[2][move_col] == 'O')
    {
        game_status = 1;
    }
    else if (board[0][0] == 'O' && board[1][1] == 'O' && board[2][2] == 'O')
    {
        game_status = 1;
    }

    // If the game is not over, the player's turn
    if (game_status == 0)
    {
        player = 'X';
    }

    // Print the board
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }

    // Check if the player has won
    if (board[move_row][0] == player && board[move_row][1] == player && board[move_row][2] == player)
    {
        game_status = 1;
    }
    else if (board[0][move_col] == player && board[1][move_col] == player && board[2][move_col] == player)
    {
        game_status = 1;
    }
    else if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        game_status = 1;
    }

    // If the game is over, print the winner or draw
    if (game_status == 1)
    {
        printf("Winner: %c\n", player);
    }
    else
    {
        printf("Draw\n");
    }

    return 0;
}