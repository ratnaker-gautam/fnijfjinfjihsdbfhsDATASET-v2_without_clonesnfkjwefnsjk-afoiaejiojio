//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

int main()
{
    int speed = 0;
    int rotation = 0;
    int timer = 0;
    char key;

    // Paranoia starts here
    while (1)
    {
        key = getchar();

        switch (key)
        {
            case 'w':
                speed = MAX_SPEED;
                break;
            case 'a':
                rotation = MAX_ROTATION;
                break;
            case 's':
                speed = -MAX_SPEED;
                break;
            case 'd':
                rotation = -MAX_ROTATION;
                break;
            case 'q':
                exit(0);
                break;
            default:
                // This is where the paranoia really kicks in
                speed = (rand() % MAX_SPEED) - MAX_SPEED / 2;
                rotation = (rand() % MAX_ROTATION) - MAX_ROTATION / 2;
                break;
        }

        timer = 0;
        while (timer < 10)
        {
            printf("Car is moving forward at speed %d and turning right at rotation %d\n", speed, rotation);
            sleep(1);
            timer++;
        }
    }

    return 0;
}