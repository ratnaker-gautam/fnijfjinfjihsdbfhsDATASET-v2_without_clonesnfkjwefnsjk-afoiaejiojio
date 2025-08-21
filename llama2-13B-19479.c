//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 40
#define MIN_TEMP -20
#define MAX_HUM 100
#define MIN_HUM 20
#define DAY_LENGTH 1000
#define NIGHT_LENGTH 2400

typedef struct {
    int temperature;
    int humidity;
} weather_data;

weather_data current_weather;

void init_weather() {
    current_weather.temperature = (int) (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    current_weather.humidity = (int) (rand() % (MAX_HUM - MIN_HUM + 1)) + MIN_HUM;
}

void update_weather() {
    if (current_weather.temperature > MAX_TEMP) {
        current_weather.temperature = MIN_TEMP;
    } else if (current_weather.temperature < MIN_TEMP) {
        current_weather.temperature = MAX_TEMP;
    }

    if (current_weather.humidity > MAX_HUM) {
        current_weather.humidity = MIN_HUM;
    } else if (current_weather.humidity < MIN_HUM) {
        current_weather.humidity = MAX_HUM;
    }
}

void print_weather() {
    printf("Current weather: \n");
    printf("Temperature: %d degrees Celsius\n", current_weather.temperature);
    printf("Humidity: %d percent\n", current_weather.humidity);
}

int main() {
    srand(time(NULL));

    init_weather();

    while (1) {
        update_weather();
        print_weather();

        if (current_weather.temperature == MAX_TEMP && current_weather.humidity == MAX_HUM) {
            break;
        }

        sleep(1);
    }

    return 0;
}