//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int player_1_piece = 1, player_2_piece = 2;
    int game_status = 0;

    // Initialize the game board
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Place the player pieces
    board[3][4] = player_1_piece;
    board[5][4] = player_2_piece;

    // Game loop
    while (!game_status)
    {
        // Get the player's move
        int move_x, move_y;
        printf("Enter your move (x, y): ");
        scanf("%d %d", &move_x, &move_y);

        // Validate the move
        if (board[move_x][move_y] != 0 || move_x < 0 || move_x >= MAX_SIZE || move_y < 0 || move_y >= MAX_SIZE)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board[move_x][move_y] = player_1_piece;

        // Check if the player has won
        game_status = check_win(board, player_1_piece);

        // If the game is not over, switch turns
        if (!game_status)
        {
            board[move_x][move_y] = player_2_piece;
        }
    }

    // Game over
    printf("Game over! The winner is: ");
    if (board[3][4] == player_1_piece)
    {
        printf("Player 1\n");
    }
    else
    {
        printf("Player 2\n");
    }

    return 0;
}

int check_win(int **board, int piece)
{
    // Check rows
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == piece && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2] && board[i][j] == board[i][j+3])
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
            if (board[i][j] == piece && board[i+1][j] == piece && board[i+2][j] == piece && board[i+3][j] == piece)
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
            if (board[i][j] == piece && board[i+1][j+1] == piece && board[i+2][j+2] == piece && board[i+3][j+3] == piece)
            {
                return 1;
            }
        }
    }

    // No win
    return 0;
}