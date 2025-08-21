//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_LIVES 3

int main()
{
    int lives = MAX_LIVES;
    char board[3][3] = {{' ', ' ', ' '}, {' ', 'O', ' '}, {' ', ' ', ' '}};
    int player_x = 0;
    int player_y = 0;

    // Game loop
    while (lives > 0)
    {
        // Display the board
        for (int y = 0; y < 3; y++)
        {
            for (int x = 0; x < 3; x++)
            {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        // Get the player's move
        int move = scanf("Enter move (1-9): ");

        // Validate the move
        if (move < 1 || move > 9)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Convert the move to coordinates
        player_x = (move - 1) % 3;
        player_y = (move - 1) / 3;

        // Check if the move is valid
        if (board[player_y][player_x] != ' ')
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Place the player's piece on the board
        board[player_y][player_x] = 'O';

        // Check if the player has won
        if (board[player_y][player_x] == 'O' && board[player_y][player_x - 1] == 'O' && board[player_y][player_x + 1] == 'O' || board[player_y][player_x] == 'O' && board[player_y - 1][player_x] == 'O' && board[player_y + 1][player_x] == 'O')
        {
            printf("Congratulations! You won!\n");
            break;
        }

        // Check if the player has lost
        if (board[player_y][player_x] == 'O' && board[player_y][player_x - 1] == 'X' && board[player_y][player_x + 1] == 'X' || board[player_y][player_x] == 'O' && board[player_y - 1][player_x] == 'X' && board[player_y + 1][player_x] == 'X')
        {
            lives--;
            printf("Game over. You lost.\n");
        }
    }

    // Final board
    for (int y = 0; y < 3; y++)
    {
        for (int x = 0; x < 3; x++)
        {
            printf("%c ", board[y][x]);
        }
        printf("\n");
    }

    return 0;
}