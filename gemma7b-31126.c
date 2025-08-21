//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i = 0;
    int j = 0;
    char direction = 'f';
    char board[10][10] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
                            };

    while (board[i][j] != '#')
    {
        switch (direction)
        {
            case 'f':
                board[i][j] = 'C';
                i++;
                break;
            case 'b':
                board[i][j] = 'C';
                i--;
                break;
            case 'r':
                board[i][j] = 'C';
                j++;
                break;
            case 'l':
                board[i][j] = 'C';
                j--;
                break;
        }

        direction = rand() % 4 + 1;
    }

    printf("The C robot has finished its journey!\n");
    printf("The board is:\n");
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}