//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Weather {
    float temperature;
    float rainfall;
    float humidity;
    float wind_speed;
    char weather_description[30];
} Weather;

void generate_weather(Weather* weather) {
    time_t t;
    double random_number;

    time(&t);
    random_number = rand() / (float)RAND_MAX;

    weather->temperature = 20.0 + 10.0 * random_number;
    weather->rainfall = 0.0;
    if (random_number < 0.2) {
        weather->rainfall = 5.0;
    } else if (random_number < 0.5) {
        weather->rainfall = 1.0;
    }
    weather->humidity = 60.0 + 10.0 * random_number;
    weather->wind_speed = 5.0 + 5.0 * random_number;

    if (weather->rainfall > 0.0) {
        strcpy(weather->weather_description, "Rainy");
    } else if (weather->wind_speed > 10.0) {
        strcpy(weather->weather_description, "Stormy");
    } else {
        strcpy(weather->weather_description, "Sunny");
    }
}

int main() {
    Weather current_weather;

    srand(time(NULL));

    while (1) {
        generate_weather(&current_weather);
        printf("\nCurrent Weather:\n");
        printf("Temperature: %.2f degrees Celsius\n", current_weather.temperature);
        printf("Rainfall: %.2f mm\n", current_weather.rainfall);
        printf("Humidity: %.2f %%\n", current_weather.humidity);
        printf("Wind Speed: %.2f m/s\n", current_weather.wind_speed);
        printf("Weather Description: %s\n", current_weather.weather_description);
        sleep(60); // Update every minute
    }

    return 0;
}