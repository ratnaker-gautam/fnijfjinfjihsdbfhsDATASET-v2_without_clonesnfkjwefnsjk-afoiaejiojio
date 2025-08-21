//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: portable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define DAYS 7
#define HOURS 24
#define MINUTES 60

struct Weather
{
    int temperature;
    int humidity;
    int wind_speed;
    char condition[20];
};

void generate_weather_data(struct Weather *weather, int day)
{
    int min_temp = 50;
    int max_temp = 80;
    int min_humidity = 30;
    int max_humidity = 70;
    int min_wind_speed = 0;
    int max_wind_speed = 20;

    weather->temperature = rand() % (max_temp - min_temp + 1) + min_temp;
    weather->humidity = rand() % (max_humidity - min_humidity + 1) + min_humidity;
    weather->wind_speed = rand() % (max_wind_speed - min_wind_speed + 1) + min_wind_speed;

    switch(day)
    {
        case 0:
            strcpy(weather->condition, "Sunny");
            break;
        case 1:
            strcpy(weather->condition, "Partly cloudy");
            break;
        case 2:
            strcpy(weather->condition, "Rainy");
            break;
        case 3:
            strcpy(weather->condition, "Thunderstorm");
            break;
        case 4:
            strcpy(weather->condition, "Snowy");
            break;
        case 5:
            strcpy(weather->condition, "Hazy");
            break;
        case 6:
            strcpy(weather->condition, "Foggy");
            break;
    }
}

void print_weather_data(struct Weather *weather)
{
    printf("Temperature: %d degrees\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind speed: %d mph\n", weather->wind_speed);
    printf("Condition: %s\n\n", weather->condition);
}

int main()
{
    srand(time(NULL));

    struct Weather weather[DAYS];

    for(int i=0; i<DAYS; i++)
    {
        generate_weather_data(&weather[i], i);
        print_weather_data(&weather[i]);
    }

    return 0;
}