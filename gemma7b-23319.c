//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x_pos = 0, y_pos = 0, direction = 1;
    int speed = 5;

    while (x_pos < 100)
    {
        switch (direction)
        {
            case 1:
                x_pos += speed;
                break;
            case 2:
                x_pos -= speed;
                break;
            case 3:
                y_pos += speed;
                break;
            case 4:
                y_pos -= speed;
                break;
        }

        printf("Position: (%d, %d)\n", x_pos, y_pos);

        if (x_pos == 100)
        {
            direction = 2;
        }
        else if (x_pos == 0)
        {
            direction = 1;
        }
        else if (y_pos == 100)
        {
            direction = 4;
        }
        else if (y_pos == 0)
        {
            direction = 3;
        }

        sleep(1);
    }

    return 0;
}