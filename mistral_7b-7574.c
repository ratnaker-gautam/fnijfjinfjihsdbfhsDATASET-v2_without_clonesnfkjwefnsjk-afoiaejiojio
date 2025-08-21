//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_TEMP 0
#define MAX_TEMP 30
#define RAIN_CHANCE 20

typedef struct {
    int temperature;
    int rain;
} Weather;

void print_weather(Weather w) {
    char *rain_str;

    if (w.rain) {
        rain_str = "raining";
    } else {
        rain_str = "sunny";
    }

    printf("The weather is %s with a temperature of %d degrees.\n", rain_str, w.temperature);
}

Weather generate_weather() {
    Weather weather;
    int rand_num;

    srand(time(NULL));

    weather.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    rand_num = rand() % 100;

    if (rand_num <= RAIN_CHANCE) {
        weather.rain = 1;
    } else {
        weather.rain = 0;
    }

    return weather;
}

int main() {
    Weather current_weather;

    current_weather = generate_weather();
    print_weather(current_weather);

    return 0;
}