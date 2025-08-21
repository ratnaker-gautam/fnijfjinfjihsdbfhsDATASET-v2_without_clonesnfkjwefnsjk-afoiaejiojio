//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    float temperature;
    int precipitation;
} Weather;

void generate_weather(Weather weather[SIZE]);
void print_weather(const Weather weather[SIZE]);
void advance_weather(Weather weather[SIZE]);

int main() {
    srand(time(NULL));
    Weather weather[SIZE];

    for (int i = 0; i < SIZE; ++i) {
        generate_weather(weather + i);
        printf("\nDay %d:\n", i + 1);
        print_weather(weather);
        advance_weather(weather);
    }

    return EXIT_SUCCESS;
}

void generate_weather(Weather* weather) {
    weather->temperature = rand() % 30 + 10;
    weather->precipitation = rand() % 11;
}

void print_weather(const Weather* weather) {
    printf("Temperature: %.1f°C\n", weather->temperature);
    if (weather->precipitation > 0) {
        printf("Precipitation: %dmm Rain\n", weather->precipitation);
    } else {
        printf("No precipitation\n");
    }
}

void advance_weather(Weather* weather) {
    int daily_temperature_change = rand() % 5 - 2;
    weather->temperature += daily_temperature_change;

    if (weather->precipitation > 0) {
        weather->precipitation -= 1;
    }

    if (weather->temperature < 0) {
        weather->temperature = 0;
    }

    if (weather->temperature > 40) {
        weather->temperature = 40;
    }
}