//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define the game board
    int board[6][6] = {
        {0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 1}
    };

    // Player's turn
    int player_turn = 1;

    // Game loop
    while (!board[2][2] && player_turn)
    {
        // Get the player's move
        int move_x, move_y;
        printf("Enter your move (x, y): ");
        scanf("%d %d", &move_x, &move_y);

        // Validate the move
        if (move_x < 0 || move_x >= 6 || move_y < 0 || move_y >= 6)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the piece
        board[move_x][move_y] = player_turn;

        // Check if the player has won
        if (board[move_x][move_y] == player_turn && board[move_x][move_y] == board[2][2])
        {
            printf("You have won!\n");
            player_turn = 0;
        }

        // Next turn
        player_turn *= -1;
    }

    // Game over
    if (!player_turn)
    {
        printf("Game over.\n");
    }
    else
    {
        printf("Draw.\n");
    }
}