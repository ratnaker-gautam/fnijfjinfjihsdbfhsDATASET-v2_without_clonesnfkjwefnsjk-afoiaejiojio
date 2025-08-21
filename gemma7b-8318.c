//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0;
    char key;

    while (1)
    {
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

        printf("x: %d, y: %d\n", x, y);

        key = getchar();

        switch (key)
        {
            case 'w':
                direction = 0;
                break;
            case 'a':
                direction = 1;
                break;
            case 's':
                direction = 2;
                break;
            case 'd':
                direction = 3;
                break;
            case 'q':
                exit(0);
                break;
        }
    }

    return 0;
}