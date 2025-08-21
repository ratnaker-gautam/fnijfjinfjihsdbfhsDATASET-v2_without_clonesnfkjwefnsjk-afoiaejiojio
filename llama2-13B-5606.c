//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TEMP 30
#define MIN_TEMP -20
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0

#define WEATHER_TYPES 5

typedef struct weather {
    int temperature;
    int wind_speed;
    char type;
} weather_t;

weather_t weather[5];

void init_weather(void);
void update_weather(void);
void print_weather(void);

int main(void) {
    srand(time(NULL));

    init_weather();

    while (1) {
        update_weather();
        print_weather();
    }

    return 0;
}

void init_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        weather[i].temperature = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        weather[i].wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED) + MIN_WIND_SPEED;
        weather[i].type = rand() % WEATHER_TYPES;
    }
}

void update_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        switch (weather[i].type) {
            case 0: // Sunny
                weather[i].temperature += 2;
                break;
            case 1: // Cloudy
                weather[i].temperature -= 1;
                break;
            case 2: // Rain
                weather[i].temperature -= 2;
                break;
            case 3: // Thunderstorm
                weather[i].temperature -= 3;
                break;
            case 4: // Snow
                weather[i].temperature -= 4;
                break;
        }

        if (weather[i].temperature < MIN_TEMP || weather[i].temperature > MAX_TEMP) {
            weather[i].type = 0; // Reset to sunny
        }

        weather[i].wind_speed += (rand() % 10) - 5;
    }
}

void print_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("Weather: %c%c%d",
            weather[i].type == 0 ? 'S' : weather[i].type == 1 ? 'C' : weather[i].type == 2 ? 'R' : weather[i].type == 3 ? 'T' : 'S',
            weather[i].temperature,
            weather[i].wind_speed);
        printf(" %d", weather[i].temperature);
        printf("\n");
    }
}