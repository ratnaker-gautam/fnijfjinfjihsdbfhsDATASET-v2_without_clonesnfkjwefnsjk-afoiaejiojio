//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10

void main()
{
    int i, j, x, y, z;
    double lat, lng, distance, bearing;
    char map[MAX][MAX] = {'0' };

    // Create a map
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            map[i][j] = '#';
        }
    }

    // Plot the destination
    map[5][5] = 'D';

    // Get the user's current position
    printf("Enter your current latitude: ");
    scanf("%lf", &lat);

    printf("Enter your current longitude: ");
    scanf("%lf", &lng);

    // Calculate the distance and bearing to the destination
    distance = sqrt(pow(lat - 5, 2) + pow(lng - 5, 2));
    bearing = atan2(lat - 5, lng - 5) * 180 / M_PI;

    // Display the navigation information
    printf("Distance to destination: %.2f miles\n", distance);
    printf("Bearing to destination: %.2f degrees\n", bearing);

    // Draw the path to the destination
    for (x = (int)lat - 1; x <= (int)lat + 1; x++)
    {
        for (y = (int)lng - 1; y <= (int)lng + 1; y++)
        {
            if (map[x][y] == 'D')
            {
                map[x][y] = 'P';
            }
        }
    }

    // Print the map
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}