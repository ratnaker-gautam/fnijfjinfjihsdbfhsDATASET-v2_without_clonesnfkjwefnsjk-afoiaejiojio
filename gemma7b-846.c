//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    int player_1_pieces = 5;
    int player_2_pieces = 5;

    char turn = 'a';

    while (player_1_pieces > 0 && player_2_pieces > 0)
    {
        printf("Enter move (e.g. e2): ");
        char move = getchar();

        switch (move)
        {
            case 'e':
                board[2][2] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            case 'a':
                board[0][0] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            case 'c':
                board[0][2] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            case 'f':
                board[2][0] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            case 'h':
                board[2][4] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            case 'g':
                board[4][2] = 1;
                player_1_pieces--;
                turn = 'b';
                break;
            default:
                printf("Invalid move.\n");
                break;
        }

        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                printf("%d ", board[r][c]);
            }
            printf("\n");
        }

        printf("Turn: %c\n", turn);
    }

    printf("Game over! Winner: ");

    if (player_1_pieces > player_2_pieces)
    {
        printf("Player 1\n");
    }
    else
    {
        printf("Player 2\n");
    }

    return 0;
}