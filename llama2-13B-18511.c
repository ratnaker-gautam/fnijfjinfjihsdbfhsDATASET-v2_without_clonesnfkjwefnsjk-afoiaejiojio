//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int pressure;
} weather_data_t;

weather_data_t current_weather;
weather_data_t next_weather;

void initialize_weather(void) {
    current_weather.temperature = (rand() % 100) - 50;
    current_weather.humidity = (rand() % 100) - 50;
    current_weather.wind_speed = (rand() % 100) - 50;
    current_weather.pressure = (rand() % 100) - 50;
}

void update_weather(void) {
    int diff = (rand() % 100) - 50;
    current_weather.temperature += diff;
    current_weather.humidity += diff;
    current_weather.wind_speed += diff;
    current_weather.pressure += diff;
}

void draw_weather(void) {
    int x, y;
    char temp[10];
    char hum[10];
    char wind[10];
    char pres[10];

    for (x = 0; x < WINDOW_WIDTH; x++) {
        for (y = 0; y < WINDOW_HEIGHT; y++) {
            if (x == 0 || x == WINDOW_WIDTH - 1 || y == 0 || y == WINDOW_HEIGHT - 1) {
                // Draw border
                printf(" ");
            } else {
                // Draw current weather conditions
                sprintf(temp, "%d", current_weather.temperature);
                sprintf(hum, "%d", current_weather.humidity);
                sprintf(wind, "%d", current_weather.wind_speed);
                sprintf(pres, "%d", current_weather.pressure);
                printf("%c", temp[0]);
                printf("%c", hum[0]);
                printf("%c", wind[0]);
                printf("%c", pres[0]);
            }
        }
    }
}

int main(void) {
    initialize_weather();

    while (1) {
        update_weather();
        draw_weather();
        sleep(1);
    }

    return 0;
}