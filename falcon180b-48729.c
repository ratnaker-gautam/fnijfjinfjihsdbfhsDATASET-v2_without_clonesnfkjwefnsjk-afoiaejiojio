//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_LENGTH 24
#define WEATHER_TYPES 5
#define WEATHER_TYPES_STR_LEN 20

typedef struct {
    char *name;
    int min_temp;
    int max_temp;
} WeatherType;

WeatherType weather_types[WEATHER_TYPES] = {
    {"Sunny", 15, 30},
    {"Cloudy", 10, 25},
    {"Rainy", 5, 20},
    {"Thunderstorm", 0, 15},
    {"Snowy", -5, 10}
};

int main() {
    srand(time(NULL));

    int day = 0;
    while (1) {
        system("clear");
        printf("Day %d\n", day);

        int weather_type_index = rand() % WEATHER_TYPES;
        WeatherType weather_type = weather_types[weather_type_index];
        int temperature = rand() % (weather_type.max_temp - weather_type.min_temp + 1) + weather_type.min_temp;

        printf("Weather: %s\n", weather_type.name);
        printf("Temperature: %d°C\n", temperature);

        printf("\n");
        fflush(stdout);

        day++;
        if (day >= DAY_LENGTH) {
            day = 0;
        }

        sleep(3600); // Simulate 1 hour
    }

    return 0;
}