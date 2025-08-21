//Gemma-7B DATASET v1.0 Category: Table Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10

int main()
{
    int num_players = 2;
    int game_board[MAX_NUM][MAX_NUM] = {0};
    int current_player = 1;
    int move_made = 0;

    // Initialize the game board
    for (int i = 0; i < MAX_NUM; i++)
    {
        for (int j = 0; j < MAX_NUM; j++)
        {
            game_board[i][j] = 0;
        }
    }

    // Game loop
    while (!move_made)
    {
        // Get the player's move
        int move_x = rand() % MAX_NUM;
        int move_y = rand() % MAX_NUM;

        // Check if the move is valid
        if (game_board[move_x][move_y] == 0)
        {
            // Make the move
            game_board[move_x][move_y] = current_player;
            move_made = 1;
        }
    }

    // Print the game board
    for (int i = 0; i < MAX_NUM; i++)
    {
        for (int j = 0; j < MAX_NUM; j++)
        {
            printf("%d ", game_board[i][j]);
        }
        printf("\n");
    }

    // End the game
    return 0;
}