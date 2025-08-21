//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define LENGTH 20

// Weather variables
int temperature;
int humidity;
int wind_speed;
int wind_direction;
int cloud_coverage;
int precipitation;

// Other variables
int day_count;
int time_of_day;
int season;

void init_weather() {
    temperature = rand() % 101;
    humidity = rand() % 101;
    wind_speed = rand() % 21 + 1;
    wind_direction = rand() % 9;
    cloud_coverage = rand() % 101;
    precipitation = rand() % 101;

    day_count = 1;
    time_of_day = rand() % 24;
    season = rand() % 4;
}

void print_weather() {
    printf("Temperature: %d\n", temperature);
    printf("Humidity: %d\n", humidity);
    printf("Wind Speed: %d\n", wind_speed);
    printf("Wind Direction: %d\n", wind_direction);
    printf("Cloud Coverage: %d\n", cloud_coverage);
    printf("Precipitation: %d\n", precipitation);
}

void update_weather() {
    temperature += rand() % 5 - 2;
    humidity += rand() % 5 - 2;
    wind_speed += rand() % 5 - 2;
    wind_direction += rand() % 9;
    cloud_coverage += rand() % 5 - 2;
    precipitation += rand() % 5 - 2;

    day_count++;
    time_of_day += rand() % 6;
    if (time_of_day >= 24) {
        time_of_day = 0;
        day_count++;
    }

    if (day_count >= 30) {
        day_count = 1;
        season++;
        if (season >= 4) {
            season = 0;
        }
    }
}

void print_forecast() {
    printf("Day %d\n", day_count);
    printf("Time of Day: %d\n", time_of_day);
    printf("Season: %d\n", season);
    printf("Weather:\n");
    print_weather();
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        print_forecast();
        update_weather();
        usleep(500000);
    }

    return 0;
}