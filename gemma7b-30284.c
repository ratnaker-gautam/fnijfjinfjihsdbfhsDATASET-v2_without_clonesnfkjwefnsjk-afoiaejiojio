//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Alan Turing
#include <stdio.h>

void main()
{
    int board[4][4] = {{0, 0, 0, 0},
                              {0, 1, 0, 0},
                              {0, 0, 1, 0},
                              {0, 0, 0, 1}};

    int move = 0;
    int player = 1;

    while (!board[2][2] && move < 25)
    {
        printf("Enter move (e.g. N, S, E, W): ");
        char move_char;
        scanf("%c", &move_char);

        switch (move_char)
        {
            case 'N':
                if (board[0][2] == 0)
                    board[0][2] = player;
                break;
            case 'S':
                if (board[3][2] == 0)
                    board[3][2] = player;
                break;
            case 'E':
                if (board[2][0] == 0)
                    board[2][0] = player;
                break;
            case 'W':
                if (board[2][3] == 0)
                    board[2][3] = player;
                break;
            default:
                printf("Invalid move.\n");
                break;
        }

        move++;
        player *= -1;
    }

    if (board[2][2] == 1)
    {
        printf("You win!\n");
    }
    else
    {
        printf("You lose!\n");
    }

    return;
}