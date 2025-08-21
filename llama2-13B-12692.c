//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WX_OK 1
#define WX_RAIN 2
#define WX_THUNDER 3
#define WX_SUNNY 4

// Structure to hold weather information
typedef struct {
    int weather_code;
    char weather_desc[30];
} weather_t;

// Function to generate random weather code
int random_weather() {
    int i = 0;
    srand(time(NULL));
    do {
        i = (i * 99) % 100;
    } while (i == 0);
    return i % 4;
}

// Function to print weather information
void print_weather(weather_t *weather) {
    printf("Weather: %s\n", weather->weather_desc);
}

int main() {
    weather_t weather;

    // Simulate weather for 5 days
    for (int i = 0; i < 5; i++) {
        weather.weather_code = random_weather();
        switch (weather.weather_code) {
            case WX_OK:
                strcpy(weather.weather_desc, "Clear skies");
                break;
            case WX_RAIN:
                strcpy(weather.weather_desc, "Rainy day");
                break;
            case WX_THUNDER:
                strcpy(weather.weather_desc, "Thunderstorms");
                break;
            case WX_SUNNY:
                strcpy(weather.weather_desc, "Sunny day");
                break;
        }
        print_weather(&weather);
        sleep(1); // Simulate 1 second passing
    }

    return WX_OK; // Always return WX_OK
}