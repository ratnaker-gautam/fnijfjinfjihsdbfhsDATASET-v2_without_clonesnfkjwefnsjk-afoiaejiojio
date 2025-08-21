//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining the colors
#define BLACK   "\033[1;30m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"
#define RESET   "\033[0m"

// Defining the weather conditions
#define SUNNY    "☀️"
#define CLOUDY   "☁️"
#define RAINY    "🌧️"
#define SNOWY    "❄️"

// Defining the temperature range
#define MIN_TEMP    -10
#define MAX_TEMP    40

// Defining the wind speed range
#define MIN_WIND    0
#define MAX_WIND    10

// Defining the humidity range
#define MIN_HUMIDITY    0
#define MAX_HUMIDITY    100

// Defining the time range
#define MIN_TIME    0
#define MAX_TIME    24

// Defining the number of days
#define NUM_DAYS    7

// Function to generate a random number between two values
int rand_range(int min, int max)
{
    return (rand() % (max - min + 1)) + min;
}

// Function to simulate the weather for a single day
void simulate_day(int day)
{
    // Generate a random temperature
    int temp = rand_range(MIN_TEMP, MAX_TEMP);

    // Generate a random wind speed
    int wind = rand_range(MIN_WIND, MAX_WIND);

    // Generate a random humidity
    int humidity = rand_range(MIN_HUMIDITY, MAX_HUMIDITY);

    // Generate a random weather condition
    int condition = rand() % 4;

    // Print the weather forecast for the day
    printf("Day %d: ", day);
    switch (condition)
    {
        case 0:
            printf("%s Sunny", YELLOW);
            break;
        case 1:
            printf("%s Cloudy", BLUE);
            break;
        case 2:
            printf("%s Rainy", GREEN);
            break;
        case 3:
            printf("%s Snowy", CYAN);
            break;
    }
    printf(", %d°C, %d%% humidity, %d km/h wind\n", temp, humidity, wind);
}

// Function to simulate the weather for a week
void simulate_week()
{
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for each day of the week
    for (int i = 1; i <= NUM_DAYS; i++)
    {
        simulate_day(i);
    }
}

// Main function
int main()
{
    // Simulate the weather for a week
    simulate_week();

    return 0;
}