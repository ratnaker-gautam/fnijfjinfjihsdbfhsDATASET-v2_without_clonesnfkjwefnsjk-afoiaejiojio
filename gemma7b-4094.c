//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char board[64] = {0};
    int turn = 0;
    char color = 'w';

    board[2] = 'W';
    board[5] = 'W';
    board[10] = 'B';
    board[15] = 'B';

    // Game Loop
    while (!board[63] || board[62] == 'W')
    {
        // Get Move
        char move = getchar();

        // Validate Move
        if (move < 'a' || move > 'h')
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make Move
        switch (turn)
        {
            case 0:
                if (board[move - 'a'] == 'W')
                {
                    board[move - 'a'] = 'O';
                    board[move - 'a' + 8] = 'W';
                    turn = 1;
                    color = 'b';
                }
                else
                {
                    printf("Invalid move.\n");
                }
                break;
            case 1:
                if (board[move - 'a'] == 'B')
                {
                    board[move - 'a'] = 'O';
                    if (board[move - 'a' + 8] == 'W')
                    {
                        board[move - 'a' + 8] = 'B';
                        turn = 0;
                        color = 'w';
                    }
                    else
                    {
                        printf("Invalid move.\n");
                    }
                }
                else
                {
                    printf("Invalid move.\n");
                }
                break;
        }

        // Print Board
        for (int i = 0; i < 64; i++)
        {
            printf("%c ", board[i]);
        }
        printf("\n");
    }

    // Game Over
    printf("Game Over!\n");

    return 0;
}