//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));

    // Create a 2D array to store the weather data
    int weather_data[5][5] = {{
        {72, 80, 85, 82, 88},
        {68, 75, 80, 78, 85},
        {62, 70, 75, 72, 80},
        {58, 68, 72, 65, 75},
        {54, 62, 67, 60, 70}
    }};

    // Print the weather data
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", weather_data[i][j]);
        }
        printf("\n");
    }

    // Simulate a random weather event
    int row = rand() % 5;
    int column = rand() % 5;
    int event_type = rand() % 3;

    // Modify the weather data
    switch (event_type)
    {
        case 0:
            weather_data[row][column] += 2;
            break;
        case 1:
            weather_data[row][column] -= 2;
            break;
        case 2:
            weather_data[row][column] *= 2;
            break;
    }

    // Print the updated weather data
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", weather_data[i][j]);
        }
        printf("\n");
    }

    return 0;
}