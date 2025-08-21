//Gemma-7B DATASET v1.0 Category: Table Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int player_1_score = 0;
    int player_2_score = 0;
    char game_board[6][6] = {{'a', 'b', 'c', 'd', 'e', 'f'},
                              {'g', 'h', 'i', 'j', 'k', 'l'},
                              {'m', 'n', 'o', 'p', 'q', 'r'},
                              {'s', 't', 'u', 'v', 'w', 'x'},
                              {'y', 'z', '_', '_', '_', '_'},
                              {'_', '_', '_', '_', '_', '_'}};

    // Place the game pieces on the board
    game_board[2][2] = 'X';
    game_board[3][3] = 'O';

    // The game loop
    while (player_1_score < 5 && player_2_score < 5)
    {
        // Get the player's move
        char move = getchar();

        // Validate the move
        if (move < 'a' || move > 'f')
        {
            printf("Invalid move!\n");
            continue;
        }

        // Place the player's piece on the board
        game_board[move - 'a'][move - 'a'] = player_1_score % 2 == 0 ? 'X' : 'O';

        // Check if the player has won
        if (game_board[move - 'a'][move - 'a'] == 'X' && player_1_score < 5)
        {
            player_1_score++;
            printf("Player 1 wins!\n");
        }
        else if (game_board[move - 'a'][move - 'a'] == 'O' && player_2_score < 5)
        {
            player_2_score++;
            printf("Player 2 wins!\n");
        }
    }

    // The game is over
    printf("Game over!\n");

    return 0;
}