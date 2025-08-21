//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x = 0, y = 0, direction = 0, speed = 10;
    char key;

    while (1)
    {
        // Get key input
        key = getchar();

        // Control robot movement
        switch (key)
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
                break;
        }

        // Display robot position
        printf("Robot position: (%d, %d)\n", x, y);

        // Update direction and speed
        if (x > 0)
        {
            direction = 1;
        }
        else if (x < 0)
        {
            direction = 3;
        }
        else if (y > 0)
        {
            direction = 2;
        }
        else if (y < 0)
        {
            direction = 4;
        }

        // Set speed based on direction
        switch (direction)
        {
            case 1:
                speed = 10;
                break;
            case 2:
                speed = 5;
                break;
            case 3:
                speed = 10;
                break;
            case 4:
                speed = 5;
                break;
        }
    }

    return 0;
}