//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char board[8][8];
    int i, j, x1, y1, x2, y2;
    char player1 = 'b', player2 = 'w';
    int player1_captures = 0, player2_captures = 0;

    // Initialize the board
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if ((i + j) % 2 == 0)
            {
                board[i][j] = '_';
            }
            else
            {
                if (i < 3)
                {
                    board[i][j] = player1;
                }
                else if (i > 4)
                {
                    board[i][j] = player2;
                }
                else
                {
                    board[i][j] = ' ';
                }
            }
        }
    }

    // Game loop
    while (1)
    {
        // Display the board
        printf("\n  ");
        for (j = 0; j < 8; j++)
        {
            printf("%d ", j + 1);
        }
        printf("\n");
        for (i = 0; i < 8; i++)
        {
            printf("%d ", i + 1);
            for (j = 0; j < 8; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Get player 1 move
        printf("Player 1 move (x1, y1, x2, y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        x1--;
        y1--;
        x2--;
        y2--;

        // Check if the move is valid
        if (board[x1][y1] != player1 || (x2 - x1) * (y2 - y1) != 1)
        {
            printf("Invalid move!\n");
            continue;
        }

        // Make the move
        board[x2][y2] = board[x1][y1];
        board[x1][y1] = ' ';

        // Check if the move is a capture
        if (abs(x2 - x1) == 2)
        {
            x1 = (x1 + x2) / 2;
            y1 = (y1 + y2) / 2;
            board[x1][y1] = ' ';
            player1_captures++;
        }

        // Check if player 1 has won
        if (player1_captures == 12)
        {
            printf("Player 1 wins!\n");
            break;
        }

        // Get player 2 move
        printf("Player 2 move (x1, y1, x2, y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        x1--;
        y1--;
        x2--;
        y2--;

        // Check if the move is valid
        if (board[x1][y1] != player2 || (x2 - x1) * (y2 - y1) != -1)
        {
            printf("Invalid move!\n");
            continue;
        }

        // Make the move
        board[x2][y2] = board[x1][y1];
        board[x1][y1] = ' ';

        // Check if the move is a capture
        if (abs(x2 - x1) == 2)
        {
            x1 = (x1 + x2) / 2;
            y1 = (y1 + y2) / 2;
            board[x1][y1] = ' ';
            player2_captures++;
        }

        // Check if player 2 has won
        if (player2_captures == 12)
        {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}