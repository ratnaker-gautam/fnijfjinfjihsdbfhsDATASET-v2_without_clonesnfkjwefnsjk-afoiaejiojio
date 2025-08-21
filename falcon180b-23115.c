//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the number of days to simulate
#define DAYS 7

// Function to print the weather condition
void print_weather(int weather)
{
    switch(weather)
    {
        case SUNNY:
            printf("It's a beautiful sunny day!\n");
            break;
        case CLOUDY:
            printf("It's a cloudy day.\n");
            break;
        case RAINY:
            printf("It's a rainy day.\n");
            break;
        case STORMY:
            printf("It's a stormy day.\n");
            break;
    }
}

// Function to simulate the weather for a given day
void simulate_weather(int day)
{
    int weather = rand() % 4; // Generate a random weather condition

    if(day == 1)
        printf("Today is the first day of the week.\n");
    else if(day == 7)
        printf("Today is the last day of the week.\n");
    else
        printf("Today is day %d of the week.\n", day);

    print_weather(weather);
}

int main()
{
    srand(time(NULL)); // Seed the random number generator

    int day = 1;
    while(day <= DAYS)
    {
        simulate_weather(day);
        day++;
    }

    return 0;
}