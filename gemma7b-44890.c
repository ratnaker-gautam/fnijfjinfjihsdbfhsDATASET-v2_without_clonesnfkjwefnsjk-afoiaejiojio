//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, i = 0, direction = 0;
    char ch;

    while (1)
    {
        printf("\n");
        for (i = 0; i < x; i++)
        {
            printf(" ");
        }
        printf("O");
        for (i = 0; i < y; i++)
        {
            printf(" ");
        }
        printf("\n");

        switch (direction)
        {
            case 0:
                x++;
                break;
            case 1:
                y++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y--;
                break;
        }

        ch = getchar();

        if (ch == 'w')
        {
            direction = 0;
        }
        else if (ch == 'a')
        {
            direction = 1;
        }
        else if (ch == 's')
        {
            direction = 2;
        }
        else if (ch == 'd')
        {
            direction = 3;
        }
    }

    return 0;
}