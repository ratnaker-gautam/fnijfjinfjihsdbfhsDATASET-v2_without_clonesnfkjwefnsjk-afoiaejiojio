//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DAY_LENGTH 86400  // number of seconds in a day
#define SUN_INTENSITY 100 // initial sun intensity
#define WINDOW_WIDTH 800 // window width
#define WINDOW_HEIGHT 600 // window height

typedef struct {
    int day; // current day
    int hour; // current hour
    int minute; // current minute
    int second; // current second
    float temperature; // current temperature
    float humidity; // current humidity
    float wind_speed; // current wind speed
    float sun_intensity; // current sun intensity
} weather_data_t;

weather_data_t weather; // global weather data

void init_weather(void) {
    weather.day = 1; // start at midnight
    weather.hour = 0;
    weather.minute = 0;
    weather.second = 0;
    weather.temperature = 20; // initial temperature
    weather.humidity = 60; // initial humidity
    weather.wind_speed = 5; // initial wind speed
    weather.sun_intensity = SUN_INTENSITY; // initial sun intensity
}

void update_weather(void) {
    // update time
    weather.hour += 1;
    if (weather.hour >= 24) {
        weather.day++;
        weather.hour = 0;
    }
    // update temperature
    weather.temperature = (weather.temperature + (rand() % 10 - 5)) / 10;
    // update humidity
    weather.humidity = (weather.humidity + (rand() % 10 - 5)) / 10;
    // update wind speed
    weather.wind_speed = (weather.wind_speed + (rand() % 10 - 5)) / 10;
    // update sun intensity
    weather.sun_intensity = (weather.sun_intensity + (rand() % 10 - 5)) / 10;
}

void draw_weather(void) {
    // clear the screen
    system("cls");
    // draw the sky
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        for (int j = 0; j < WINDOW_WIDTH; j++) {
            if (i % 2 == 0) {
                printf(" ");
            } else {
                printf("~");
            }
        }
        printf("\n");
    }
    // draw the clouds
    for (int i = 0; i < 10; i++) {
        int x = rand() % WINDOW_WIDTH;
        int y = rand() % WINDOW_HEIGHT;
        printf("*");
    }
    // draw the sun
    if (weather.hour >= 6 && weather.hour < 12) {
        int x = WINDOW_WIDTH / 2;
        int y = WINDOW_HEIGHT / 2;
        printf("☀");
    }
    // draw the wind
    for (int i = 0; i < WINDOW_WIDTH; i++) {
        if (i % 2 == 0) {
            printf(" ");
        } else {
            printf("|");
        }
    }
    printf("\n");
    // draw the temperature and humidity
    printf("Temp: %d°C, Humidity: %d%%\n", weather.temperature, weather.humidity);
    // draw the wind speed
    printf("Wind Speed: %d m/s\n", weather.wind_speed);
    // draw the sun intensity
    printf("Sun Intensity: %d%%\n", weather.sun_intensity);
}

int main(void) {
    init_weather();
    while (1) {
        update_weather();
        draw_weather();
        system("pause");
    }
    return 0;
}