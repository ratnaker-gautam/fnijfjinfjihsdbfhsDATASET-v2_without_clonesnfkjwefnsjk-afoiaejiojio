//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int x = 0, y = 0, mx = 5, my = 5, board[5][5] = {{0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}};

    system("cls");

    while (1)
    {
        printf("Enter the direction (w, a, s, d): ");
        char dir;
        scanf("%c", &dir);

        switch (dir)
        {
            case 'w':
                if (y > 0)
                {
                    board[x][y] = 0;
                    y--;
                    board[x][y] = 1;
                }
                break;
            case 'a':
                if (x > 0)
                {
                    board[x][y] = 0;
                    x--;
                    board[x][y] = 1;
                }
                break;
            case 's':
                if (y < mx - 1)
                {
                    board[x][y] = 0;
                    y++;
                    board[x][y] = 1;
                }
                break;
            case 'd':
                if (x < my - 1)
                {
                    board[x][y] = 0;
                    x++;
                    board[x][y] = 1;
                }
                break;
            default:
                printf("Invalid direction.\n");
        }

        system("cls");

        for (int i = 0; i < mx; i++)
        {
            for (int j = 0; j < my; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        if (board[x][y] == 2)
        {
            printf("Congratulations! You won!");
            break;
        }
    }

    return 0;
}