//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MIN_TEMP 0
#define MAX_TEMP 30
#define RAIN_CHANCE 30

typedef struct {
    int temperature;
    int rain;
} Weather;

void generate_weather(Weather *weather) {
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->rain = rand() % 100;
}

void print_weather(const Weather *weather) {
    printf("Temperature: %d degrees Celsius\n", weather->temperature);
    if (weather->rain) {
        printf("It is raining!\n");
    } else {
        printf("No rain today.\n");
    }
}

int main() {
    srand(time(NULL));
    Weather weather[SIZE];

    for (int i = 0; i < SIZE; ++i) {
        generate_weather(&weather[i]);
        printf("-------------------------\n");
        print_weather(&weather[i]);
        if (weather[i].rain) {
            printf("Bring an umbrella!\n");
        }
        if (weather[i].temperature > 25) {
            printf("This is a wonderful day!\n");
        }
        if (weather[i].temperature < 10) {
            printf("It's freezing outside!\n");
        }
        if (weather[i].rain && weather[i].temperature < 15) {
            printf("Brrr, it's cold and raining!\n");
        }
    }

    return 0;
}