//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int main()
{
    // Game Variables
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int player_1_color = 1;
    int player_2_color = 2;
    int current_player = player_1_color;
    int game_status = 0;

    // Initialize the game board
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Game Loop
    while (!game_status)
    {
        // Get the player's move
        int move_x;
        int move_y;

        printf("Enter your move (x, y): ");
        scanf("%d %d", &move_x, &move_y);

        // Validate the move
        if (move_x < 0 || move_x >= MAX_SIZE || move_y < 0 || move_y >= MAX_SIZE)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Check if the move is valid
        if (board[move_x][move_y] != 0)
        {
            printf("That move is not valid. Please try again.\n");
            continue;
        }

        // Make the move
        board[move_x][move_y] = current_player;

        // Check if the player has won
        game_status = check_win(board, current_player);

        // Switch to the next player
        current_player = (current_player == player_1_color) ? player_2_color : player_1_color;
    }

    // Game Over
    printf("Game Over!\n");

    return 0;
}

int check_win(int **board, int player_color)
{
    // Check rows
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == player_color && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2] && board[i][j] == board[i][j+3])
            {
                return 1;
            }
        }
    }

    // Check columns
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[j][i] == player_color && board[j][i] == board[j+1][i] && board[j][i] == board[j+2][i] && board[j][i] == board[j+3][i])
            {
                return 1;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == player_color && board[i][j] == board[i+1][j+1] && board[i][j] == board[i+2][j+2] && board[i][j] == board[i+3][j+3])
            {
                return 1;
            }
        }
    }

    // No winner
    return 0;
}