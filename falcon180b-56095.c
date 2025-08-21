//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS 24
#define NUM_MINUTES 60

// Function to generate random weather conditions
int get_weather()
{
    int weather = rand() % 5;

    if (weather == 0)
    {
        printf("It's a sunny day!\n");
    }
    else if (weather == 1)
    {
        printf("It's a cloudy day.\n");
    }
    else if (weather == 2)
    {
        printf("It's a rainy day.\n");
    }
    else if (weather == 3)
    {
        printf("It's a stormy day.\n");
    }
    else
    {
        printf("It's a weird day.\n");
    }

    return weather;
}

// Function to simulate a day
void simulate_day(int day)
{
    int i;
    int weather;

    // Simulate the weather for each hour of the day
    for (i = 0; i < NUM_HOURS; i++)
    {
        weather = get_weather();

        // Print the weather condition for the current hour
        printf("Hour %d: ", i + 1);
        if (weather == 0)
        {
            printf("Sunny\n");
        }
        else if (weather == 1)
        {
            printf("Cloudy\n");
        }
        else if (weather == 2)
        {
            printf("Rainy\n");
        }
        else if (weather == 3)
        {
            printf("Stormy\n");
        }
        else
        {
            printf("Weird\n");
        }

        // Wait for a minute before simulating the next hour
        sleep(60);
    }
}

// Function to simulate a week
void simulate_week()
{
    int i;

    // Simulate the weather for each day of the week
    for (i = 0; i < NUM_DAYS; i++)
    {
        printf("Day %d:\n", i + 1);
        simulate_day(i);
        printf("\n");
    }
}

int main()
{
    srand(time(NULL));
    simulate_week();

    return 0;
}