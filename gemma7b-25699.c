//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Map dimensions
    int x_max = 1000;
    int y_max = 1000;

    // Current position
    int x_curr = 500;
    int y_curr = 500;

    // Destination position
    int x_dest = 250;
    int y_dest = 250;

    // Distance calculation
    int distance = abs(x_dest - x_curr) + abs(y_dest - y_curr);

    // Directions
    char direction = 'N';

    // If destination is to the east, direction is E
    if (x_dest - x_curr > 0)
    {
        direction = 'E';
    }

    // If destination is to the west, direction is W
    else if (x_dest - x_curr < 0)
    {
        direction = 'W';
    }

    // If destination is to the south, direction is S
    else if (y_dest - y_curr < 0)
    {
        direction = 'S';
    }

    // If destination is to the north, direction is N
    else if (y_dest - y_curr > 0)
    {
        direction = 'N';
    }

    // Display navigation instructions
    printf("Navigation Instructions:\n");
    printf("Current position: (%d, %d)\n", x_curr, y_curr);
    printf("Destination position: (%d, %d)\n", x_dest, y_dest);
    printf("Distance: %d\n", distance);
    printf("Direction: %c\n", direction);

    return 0;
}