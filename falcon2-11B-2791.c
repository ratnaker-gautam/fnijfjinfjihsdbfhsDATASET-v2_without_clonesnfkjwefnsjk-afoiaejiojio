//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>

int main()
{
    // Define variables
    int x = 0;
    int y = 0;
    int z = 0;

    // Define the movement function
    void move()
    {
        // Move forward
        if (x < 10) {
            printf("Moving forward...\n");
            x++;
        }

        // Move backward
        else if (x > 0) {
            printf("Moving backward...\n");
            x--;
        }

        // Turn left
        else if (y < 10) {
            printf("Turning left...\n");
            y++;
        }

        // Turn right
        else if (y > 0) {
            printf("Turning right...\n");
            y--;
        }

        // Rotate
        else if (z < 10) {
            printf("Rotating...\n");
            z++;
        }

        // Stop
        else {
            printf("Stopped.\n");
            return;
        }
    }

    // Loop to control the robot movement
    while (1)
    {
        move();
    }

    return 0;
}