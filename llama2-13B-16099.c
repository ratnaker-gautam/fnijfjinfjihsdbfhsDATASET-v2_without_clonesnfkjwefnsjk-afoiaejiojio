//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WX_OK 0
#define WX_RAIN 1
#define WX_THUNDER 2
#define WX_CLOUDY 3
#define WX_SUNNY 4

typedef struct {
    int weather_code;
    char description[50];
} weather_t;

weather_t get_weather(void) {
    weather_t w;
    w.weather_code = WX_OK;
    w.description[0] = '\0';

    int r = rand() % 5;
    if (r == 0) {
        w.weather_code = WX_SUNNY;
        strcpy(w.description, "Sunny");
    } else if (r == 1) {
        w.weather_code = WX_CLOUDY;
        strcpy(w.description, "Cloudy");
    } else if (r == 2) {
        w.weather_code = WX_THUNDER;
        strcpy(w.description, "Thunderstorm");
    } else if (r == 3) {
        w.weather_code = WX_RAIN;
        strcpy(w.description, "Rain");
    } else {
        w.weather_code = WX_OK;
        strcpy(w.description, "Unknown");
    }
    return w;
}

int main(void) {
    weather_t current_weather = get_weather();

    printf("Current weather: %s (%d)\n", current_weather.description, current_weather.weather_code);

    // Simulate a day in the life of a weather station
    for (int i = 0; i < 24; i++) {
        current_weather = get_weather();
        printf("%d %s\n", i, current_weather.description);
        sleep(1); // Simulate the passage of time
    }

    return 0;
}