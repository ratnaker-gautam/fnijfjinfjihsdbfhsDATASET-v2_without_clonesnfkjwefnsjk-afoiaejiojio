//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_TEMP 100
#define MIN_TEMP -50
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND 100
#define MIN_WIND 0
#define MAX_CLOUD 100
#define MIN_CLOUD 0
#define MAX_RAIN 100
#define MIN_RAIN 0
#define MAX_SNOW 100
#define MIN_SNOW 0

typedef struct {
    int temp;
    int humidity;
    int wind;
    int cloud;
    int rain;
    int snow;
} weather;

weather get_weather(int x, int y) {
    weather w;
    w.temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    w.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    w.wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
    w.cloud = rand() % (MAX_CLOUD - MIN_CLOUD + 1) + MIN_CLOUD;
    w.rain = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;
    w.snow = rand() % (MAX_SNOW - MIN_SNOW + 1) + MIN_SNOW;
    return w;
}

void print_weather(weather w) {
    printf("Temperature: %d\n", w.temp);
    printf("Humidity: %d\n", w.humidity);
    printf("Wind: %d\n", w.wind);
    printf("Cloudiness: %d\n", w.cloud);
    printf("Rainfall: %d\n", w.rain);
    printf("Snowfall: %d\n", w.snow);
}

int main() {
    srand(time(NULL));
    int x = 0, y = 0;
    weather w;
    while(1) {
        system("clear");
        printf("Current weather at (%d, %d):\n", x, y);
        print_weather(w);
        printf("\nPress any key to update weather...\n");
        getchar();
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        w = get_weather(x, y);
    }
    return 0;
}