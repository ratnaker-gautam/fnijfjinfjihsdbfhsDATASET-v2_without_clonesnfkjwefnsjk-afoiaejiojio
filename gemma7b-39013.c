//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int x = 0, y = 0, dx = 1, dy = 1, speed = 5;
    char c;

    system("clear");

    while (1)
    {
        c = getchar();

        switch (c)
        {
            case 'w':
                y -= speed;
                break;
            case 'a':
                x -= speed;
                break;
            case 's':
                y += speed;
                break;
            case 'd':
                x += speed;
                break;
            case 'q':
                exit(0);
            default:
                break;
        }

        system("clear");

        printf("x: %d, y: %d\n", x, y);

        // Shape shifting
        if (x > 50)
        {
            dx = -1;
            dy = 1;
        }
        else if (x < -50)
        {
            dx = 1;
            dy = 1;
        }
        if (y > 50)
        {
            dx = 1;
            dy = -1;
        }
        else if (y < -50)
        {
            dx = -1;
            dy = -1;
        }

        x += dx * speed;
        y += dy * speed;
    }

    return 0;
}