//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char day[10];
    char date[10];
    int temperature;
    int humidity;
    int windSpeed;
} weather_data_t;

weather_data_t current_weather;

void init_weather() {
    current_weather.day[0] = 'S';
    current_weather.date[0] = 'M';
    current_weather.temperature = 22;
    current_weather.humidity = 60;
    current_weather.windSpeed = 5;
}

void print_weather() {
    printf("Current Weather: %s, %s %d°C, %d%% Humidity, %d m/s Wind\n",
           current_weather.day, current_weather.date, current_weather.temperature,
           current_weather.humidity, current_weather.windSpeed);
}

void update_weather() {
    srand(time(NULL));
    int temp_change = rand() % 5 - 2;
    current_weather.temperature += temp_change;
    if (current_weather.temperature < 0) {
        current_weather.temperature = 0;
    }
    print_weather();
}

void draw_sky(int x, int y, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i % 2 == 0) {
                printf("   ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_weather();
    while (1) {
        print_weather();
        update_weather();
        draw_sky(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_WIDTH, WINDOW_HEIGHT);
        getchar();
    }
    return 0;
}