//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUNRISE 6
#define SUNSET 18
#define MIN_TEMP -10
#define MAX_TEMP 30
#define RAIN_CHANCE 10

typedef struct {
    int hour;
    int temp;
    int is_raining;
} Weather;

Weather generate_weather(int hour) {
    Weather w;
    w.hour = hour;

    if (hour < SUNRISE || hour > SUNSET) {
        w.temp = MIN_TEMP;
        w.is_raining = 0;
    } else {
        w.temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        w.is_raining = rand() % 100 < RAIN_CHANCE;
    }

    return w;
}

void print_weather(Weather w) {
    char *weather_description;

    if (w.is_raining) {
        weather_description = "raining";
    } else {
        weather_description = "sunny";
    }

    printf("It's %s at %d degrees Celsius.\n", weather_description, w.temp);
}

int main() {
    int days = 14;
    int hours_per_day = 24;
    srand(time(NULL));

    printf("Welcome to Cheerful Weather Simulator!\n");

    for (int day = 1; day <= days; day++) {
        printf("\nDay %d:\n", day);

        for (int hour = 0; hour < hours_per_day; hour++) {
            Weather weather = generate_weather(hour);
            print_weather(weather);
        }
    }

    printf("\nThank you for using Cheerful Weather Simulator! Have a great day!\n");

    return 0;
}