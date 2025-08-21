//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

struct weather {
    char description[100];
    int temperature;
    int humidity;
    int wind_speed;
};

void generate_weather(struct weather *weather) {
    weather->temperature = rand() % 50 + 1;
    weather->humidity = rand() % 101;
    weather->wind_speed = rand() % 21 + 1;

    if (weather->temperature <= 10) {
        strcpy(weather->description, "Freezing");
    } else if (weather->temperature <= 20) {
        strcpy(weather->description, "Cold");
    } else if (weather->temperature <= 30) {
        strcpy(weather->description, "Mild");
    } else if (weather->temperature <= 40) {
        strcpy(weather->description, "Warm");
    } else {
        strcpy(weather->description, "Hot");
    }

    if (weather->humidity <= 30) {
        strcat(weather->description, " and dry");
    } else if (weather->humidity <= 60) {
        strcat(weather->description, " and comfortable");
    } else if (weather->humidity <= 80) {
        strcat(weather->description, " and humid");
    } else {
        strcat(weather->description, " and very humid");
    }

    if (weather->wind_speed <= 5) {
        strcat(weather->description, " with light breeze");
    } else if (weather->wind_speed <= 15) {
        strcat(weather->description, " with moderate breeze");
    } else {
        strcat(weather->description, " with strong winds");
    }
}

int main() {
    srand(time(NULL));

    struct weather today_weather;
    struct weather tomorrow_weather;

    int current_day = 1;

    while (current_day <= MAX_DAYS) {
        printf("Day %d:\n", current_day);
        generate_weather(&today_weather);
        printf("Today's weather: %s\n", today_weather.description);

        current_day++;

        for (int i = 0; i < MAX_HOURS; i++) {
            if (i == 6 || i == 12 || i == 18) {
                generate_weather(&tomorrow_weather);
                printf("Tomorrow's weather at %02d:%02d:%02d: %s\n", i, 0, 0, tomorrow_weather.description);
            }
        }
    }

    return 0;
}