//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10

int main()
{
    // Define a 2D array to store the map
    int map[MAX][MAX] = {{0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                              0, 1, 1, 1, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 1, 1, 0, 0, 0, 0, 0,
                              0, 0, 1, 1, 1, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 1, 1, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 1, 1, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0
                              }};

    // Define the GPS coordinates
    int x = 5;
    int y = 5;

    // Define the destination coordinates
    int dest_x = 2;
    int dest_y = 7;

    // Calculate the distance to the destination
    int distance = calculateDistance(x, y, dest_x, dest_y);

    // Print the distance to the destination
    printf("The distance to the destination is: %d", distance);

    // Calculate the direction to the destination
    int direction = calculateDirection(x, y, dest_x, dest_y);

    // Print the direction to the destination
    printf("The direction to the destination is: %d", direction);

    return 0;
}

int calculateDistance(int x, int y, int dest_x, int dest_y)
{
    int dx = dest_x - x;
    int dy = dest_y - y;

    int distance = (int)sqrt(dx * dx + dy * dy);

    return distance;
}

int calculateDirection(int x, int y, int dest_x, int dest_y)
{
    int dx = dest_x - x;
    int dy = dest_y - y;

    int direction = (int)atan2(dy, dx) * 180 / M_PI;

    return direction;
}