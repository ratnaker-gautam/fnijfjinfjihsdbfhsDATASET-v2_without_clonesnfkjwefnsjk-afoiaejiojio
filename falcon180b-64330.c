//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_RAIN 10
#define MAX_SNOW 10
#define MAX_TEMP 100
#define MIN_TEMP -100

enum WEATHER {
    SUNNY = 0,
    CLOUDY,
    RAINY,
    SNOWY
};

struct Weather {
    enum WEATHER type;
    int temp;
    int rain;
    int snow;
};

void init_weather(struct Weather* weather) {
    weather->type = SUNNY;
    weather->temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->rain = 0;
    weather->snow = 0;
}

void update_weather(struct Weather* weather) {
    switch (weather->type) {
        case SUNNY:
            if (rand() % 2 == 0) {
                weather->type = CLOUDY;
            }
            break;
        case CLOUDY:
            if (rand() % 3 == 0) {
                weather->type = RAINY;
            } else if (rand() % 5 == 0) {
                weather->type = SNOWY;
            }
            break;
        case RAINY:
            if (weather->rain >= MAX_RAIN) {
                weather->type = CLOUDY;
            } else {
                weather->rain++;
            }
            break;
        case SNOWY:
            if (weather->snow >= MAX_SNOW) {
                weather->type = CLOUDY;
            } else {
                weather->snow++;
            }
            break;
    }
}

void print_weather(const struct Weather* weather) {
    char* icon;
    switch (weather->type) {
        case SUNNY:
            icon = "\x1b[32m☀\x1b[0m";
            break;
        case CLOUDY:
            icon = "\x1b[37m☁\x1b[0m";
            break;
        case RAINY:
            icon = "\x1b[36m☔\x1b[0m";
            break;
        case SNOWY:
            icon = "\x1b[37m❄\x1b[0m";
            break;
    }
    printf("\x1b[2J\x1b[H");
    printf("Weather: %s\n", icon);
    printf("Temperature: %d°C\n", weather->temp);
    printf("Rain: %dmm\n", weather->rain);
    printf("Snow: %dmm\n", weather->snow);
}

int main() {
    srand(time(NULL));
    struct Weather weather;
    init_weather(&weather);

    while (1) {
        system("clear");
        print_weather(&weather);
        update_weather(&weather);
        sleep(5);
    }

    return 0;
}