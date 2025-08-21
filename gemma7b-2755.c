//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");

    // Map dimensions
    int x = 10, y = 10;

    // Car position
    int car_x = 2, car_y = 3;

    // Destination position
    int dest_x = 8, dest_y = 7;

    // Display map
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            if (i == car_x && j == car_y)
            {
                printf("C");
            }
            else if (i == dest_x && j == dest_y)
            {
                printf("D");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    // Calculate direction
    int dx = dest_x - car_x;
    int dy = dest_y - car_y;
    int direction = atan2(dy, dx) * 180 / 3.14159;

    // Turn the car
    printf("Turn the car %d degrees.\n", direction);

    // Drive forward
    printf("Drive forward.\n");

    // Arrive at the destination
    printf("You have arrived at your destination.\n");

    return 0;
}