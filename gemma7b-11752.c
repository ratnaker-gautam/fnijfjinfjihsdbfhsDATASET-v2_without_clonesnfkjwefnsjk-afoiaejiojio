//Gemma-7B DATASET v1.0 Category: Table Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, k, player_1_score = 0, player_2_score = 0;
    char board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    // Player 1 moves
    board[2][2] = 'X';
    board[3][2] = 'X';

    // Player 2 moves
    board[1][3] = 'O';
    board[2][3] = 'O';

    // Check if Player 1 won
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 6; j++)
        {
            if (board[i][j] == 'X' && (board[i][0] == 'X' || board[0][j] == 'X' || board[i][j] == board[0][0]))
            {
                player_1_score++;
                break;
            }
        }
    }

    // Check if Player 2 won
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 6; j++)
        {
            if (board[i][j] == 'O' && (board[i][0] == 'O' || board[0][j] == 'O' || board[i][j] == board[0][0]))
            {
                player_2_score++;
                break;
            }
        }
    }

    // If no one won, it's a draw
    if (player_1_score == 0 && player_2_score == 0)
    {
        printf("It's a draw!");
    }

    // Print the game board
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 6; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Print the scores
    printf("Player 1 score: %d", player_1_score);
    printf("\n");
    printf("Player 2 score: %d", player_2_score);

    return 0;
}