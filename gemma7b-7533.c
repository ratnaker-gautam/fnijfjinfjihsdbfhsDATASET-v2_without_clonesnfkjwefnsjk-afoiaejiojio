//Gemma-7B DATASET v1.0 Category: Table Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void play_game()
{
    // Declare variables
    int score = 0;
    int lives = 3;
    char board[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};

    // Initialize the board
    board[1][1] = 'X';

    // Game loop
    while (lives > 0 && score < 10)
    {
        // Get the player's move
        int row, column;
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter column: ");
        scanf("%d", &column);

        // Check if the move is valid
        if (board[row][column] != ' ' || row < 1 || row > 3 || column < 1 || column > 3)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the player's mark on the board
        board[row][column] = 'O';

        // Check if the player has won
        if (check_win(board, row, column))
        {
            score++;
            printf("You won!\n");
        }
        else
        {
            // Check if the player has lost
            if (board[2][2] == 'O')
            {
                lives--;
                printf("You lost.\n");
            }
            else
            {
                // Print the board
                print_board(board);
            }
        }
    }

    // End of game
    printf("Thank you for playing!\n");
}

void print_board(char board[3][3])
{
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }
}

int check_win(char board[3][3], int row, int column)
{
    // Check rows
    for (int r = 0; r < 3; r++)
    {
        if (board[r][column] == 'O' && board[r][0] == 'O' && board[r][2] == 'O')
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < 3; c++)
    {
        if (board[row][c] == 'O' && board[0][c] == 'O' && board[2][c] == 'O')
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[row][column] == 'O' && board[0][0] == 'O' && board[2][2] == 'O')
    {
        return 1;
    }

    // No win
    return 0;
}

int main()
{
    play_game();

    return 0;
}