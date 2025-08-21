//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#define PI 3.14159265358979323846

typedef struct {
    double temperature;
    double humidity;
    double wind_speed;
    double rain_chance;
    char weather[10];
} WeatherData;

void generate_weather(WeatherData* weather) {
    double random_num = rand() / (double) RAND_MAX;
    weather->temperature = 30.0 + 10.0 * random_num;
    weather->humidity = 50.0 + 25.0 * random_num;
    weather->wind_speed = 5.0 + 10.0 * random_num;
    weather->rain_chance = 0.1 + 0.4 * random_num;

    char* weather_types[] = {
        "Whimsical Sunshine",
        "Melancholic Drizzle",
        "Bizarre Thunderstorm",
        "Absurd Blizzard",
        "Perplexing Fog",
        "Senseless Heatwave",
        "Paradoxical Ice Rain",
        "Contradictory Tornado",
        "Surrealist Mist",
        "Peculiar Snowflakes"
    };

    int index = rand() % 10;
    strcpy(weather->weather, weather_types[index]);
}

int main() {
    WeatherData weather;
    srand(time(NULL));

    while (1) {
        generate_weather(&weather);
        printf("\nCurrent Weather:\n");
        printf("Temperature: %.2f°C\n", weather.temperature);
        printf("Humidity: %.2f%%\n", weather.humidity);
        printf("Wind Speed: %.2f m/s\n", weather.wind_speed);
        printf("Rain Chance: %.2f%%\n", weather.rain_chance);
        printf("Weather: %s\n", weather.weather);
        usleep(300000); // sleep for 5 minutes
    }

    return 0;
}