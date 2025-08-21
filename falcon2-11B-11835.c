//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Alan Turing
#include <stdio.h>
#include <time.h>

int main()
{
    int x = 0;
    int y = 0;
    int obstacles = 0;
    int delay = 1000;
    char direction = 'U';

    printf("You are in your spaceship, ready for a space adventure!\n");
    printf("Your current position is (%d, %d).\n", x, y);
    printf("You have encountered %d obstacles.\n", obstacles);

    while (obstacles < 10)
    {
        switch (direction)
        {
            case 'U':
                y++;
                break;
            case 'D':
                y--;
                break;
            case 'L':
                x--;
                break;
            case 'R':
                x++;
                break;
        }

        if (x < 0 || x > 10 || y < 0 || y > 10)
        {
            printf("You have hit an obstacle.\n");
            obstacles++;
        }
        else
        {
            printf("You are moving in %c direction.\n", direction);
            printf("Your current position is (%d, %d).\n", x, y);
        }

        usleep(delay);
    }

    printf("You have reached a black hole!\n");
    printf("Game over!\n");

    return 0;
}