//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct WeatherData
{
    int temperature;
    int humidity;
    int precipitation;
} WeatherData;

WeatherData weatherData[MAX_SIZE];

void initializeWeatherData()
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        weatherData[i].temperature = 0;
        weatherData[i].humidity = 0;
        weatherData[i].precipitation = 0;
    }
}

void simulateWeather()
{
    time_t t;
    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++)
    {
        weatherData[i].temperature = rand() % 20 + 10;
        weatherData[i].humidity = rand() % 50 + 10;
        weatherData[i].precipitation = rand() % 3 + 1;
    }
}

void displayWeatherData()
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        printf("Location: %d\n", i);
        printf("Temperature: %d\n", weatherData[i].temperature);
        printf("Humidity: %d\n", weatherData[i].humidity);
        printf("Precipitation: %d\n", weatherData[i].precipitation);
        printf("\n");
    }
}

int main()
{
    initializeWeatherData();
    simulateWeather();
    displayWeatherData();

    return 0;
}