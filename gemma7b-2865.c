//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAIN 10

int main()
{
    int i, j, k, rain, x, y;
    time_t t;
    srand(time(NULL));

    // Create a 2D array to store the weather data
    int weather[10][10] = {0};

    // Initialize the rain amount
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            weather[i][j] = rand() % MAX_RAIN;
        }
    }

    // Print the weather data
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", weather[i][j]);
        }
        printf("\n");
    }

    // Simulate the wind blowing
    for (k = 0; k < 5; k++)
    {
        // Randomly choose two points in the grid
        x = rand() % 10;
        y = rand() % 10;

        // Swap the weather data at those two points
        int temp = weather[x][y];
        weather[x][y] = weather[y][x];
        weather[y][x] = temp;
    }

    // Print the weather data after simulating the wind blowing
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", weather[i][j]);
        }
        printf("\n");
    }

    return 0;
}