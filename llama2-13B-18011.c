//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int DAY_LENGTH = 24;
const int WEATHER_TYPES = 5;
const int CITY_NAME_LENGTH = 20;

// Structures
typedef struct {
    int day;
    int weather;
    int temperature;
    int humidity;
} weather_data_t;

// Functions
void generate_weather(weather_data_t *data);
void print_weather(weather_data_t *data);
void update_weather(weather_data_t *data);

int main() {
    weather_data_t data;
    data.day = 1;
    data.weather = 0; // Clear
    data.temperature = 25;
    data.humidity = 60;

    while (1) {
        generate_weather(&data);
        update_weather(&data);
        print_weather(&data);

        // Simulate a day
        for (int i = 0; i < DAY_LENGTH; i++) {
            if (data.day == DAY_LENGTH) {
                data.day = 1; // Reset day
            }
            data.day++;
        }
    }

    return 0;
}

void generate_weather(weather_data_t *data) {
    int weather_type = rand() % WEATHER_TYPES;

    switch (weather_type) {
        case 0:
            data->weather = 0; // Clear
            break;
        case 1:
            data->weather = 1; // Rain
            break;
        case 2:
            data->weather = 2; // Cloudy
            break;
        case 3:
            data->weather = 3; // Snow
            break;
        case 4:
            data->weather = 4; // Thunderstorm
            break;
        default:
            data->weather = 0; // Clear
            break;
    }
}

void print_weather(weather_data_t *data) {
    printf("Weather for %s on %d:\n", data->day, data->weather);
    switch (data->weather) {
        case 0:
            printf("Clear\n");
            break;
        case 1:
            printf("Rain\n");
            break;
        case 2:
            printf("Cloudy\n");
            break;
        case 3:
            printf("Snow\n");
            break;
        case 4:
            printf("Thunderstorm\n");
            break;
        default:
            printf("Clear\n");
            break;
    }
}

void update_weather(weather_data_t *data) {
    int weather_type = rand() % WEATHER_TYPES;

    switch (weather_type) {
        case 0:
            data->temperature += 2;
            break;
        case 1:
            data->temperature -= 3;
            break;
        case 2:
            data->humidity += 10;
            break;
        case 3:
            data->humidity -= 15;
            break;
        case 4:
            data->temperature += 5;
            break;
        default:
            data->temperature += 2;
            break;
    }
}