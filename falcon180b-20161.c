//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int precipitation;
    int cloud_cover;
} Weather;

void generate_random_weather(Weather *weather) {
    weather->temperature = rand() % 100;
    weather->humidity = rand() % 100;
    weather->wind_speed = rand() % 50;
    weather->precipitation = rand() % 3;
    weather->cloud_cover = rand() % 3;
}

void print_weather(Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind Speed: %d\n", weather.wind_speed);
    printf("Precipitation: %d\n", weather.precipitation);
    printf("Cloud Cover: %d\n", weather.cloud_cover);
}

int main() {
    srand(time(NULL));

    Weather current_weather;
    generate_random_weather(&current_weather);

    int day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;

    while (day < MAX_DAYS) {
        printf("Day %d\n", day);

        for (int i = 0; i < MAX_HOURS; i++) {
            for (int j = 0; j < MAX_MINUTES; j++) {
                for (int k = 0; k < MAX_SECONDS; k++) {
                    generate_random_weather(&current_weather);
                    print_weather(current_weather);
                    second++;

                    if (second == MAX_SECONDS) {
                        minute++;
                        second = 0;
                    }

                    if (minute == MAX_MINUTES) {
                        hour++;
                        minute = 0;
                    }

                    if (hour == MAX_HOURS) {
                        day++;
                        hour = 0;
                    }
                }
            }
        }
    }

    return 0;
}