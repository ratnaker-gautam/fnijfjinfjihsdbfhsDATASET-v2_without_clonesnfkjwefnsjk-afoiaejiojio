//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAIN 10
#define MAX_WIND 5
#define MAX_SNOW 3

int main()
{
    srand(time(NULL));

    // Create a 2D array to store the weather data
    int weather_data[MAX_RAIN][MAX_WIND][MAX_SNOW] = {{0}};

    // Simulate rain
    for (int r = 0; r < MAX_RAIN; r++)
    {
        for (int w = 0; w < MAX_WIND; w++)
        {
            weather_data[r][w][0] = rand() % 10;
        }
    }

    // Simulate wind
    for (int r = 0; r < MAX_RAIN; r++)
    {
        for (int w = 0; w < MAX_WIND; w++)
        {
            weather_data[r][w][1] = rand() % MAX_WIND;
        }
    }

    // Simulate snow
    for (int r = 0; r < MAX_RAIN; r++)
    {
        for (int w = 0; w < MAX_WIND; w++)
        {
            weather_data[r][w][2] = rand() % MAX_SNOW;
        }
    }

    // Print the weather data
    for (int r = 0; r < MAX_RAIN; r++)
    {
        for (int w = 0; w < MAX_WIND; w++)
        {
            printf("Rain: %d, Wind: %d, Snow: %d\n", weather_data[r][w][0], weather_data[r][w][1], weather_data[r][w][2]);
        }
    }

    return 0;
}