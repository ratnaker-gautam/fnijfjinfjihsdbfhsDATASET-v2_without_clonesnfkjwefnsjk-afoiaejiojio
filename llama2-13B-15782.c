//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 10
#define WIND_SPEED 20

typedef struct {
    int temperature;
    int humidity;
} weather_data_t;

weather_data_t get_weather_data(void) {
    weather_data_t data;
    data.temperature = (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
    data.humidity = (rand() % 100) + 10;
    return data;
}

void print_weather(weather_data_t data) {
    printf("The current weather is: \n");
    printf("Temperature: %d degrees Celsius\n", data.temperature);
    printf("Humidity: %d percent\n", data.humidity);
}

int main(void) {
    srand(time(NULL));

    weather_data_t data = get_weather_data();
    print_weather(data);

    while (1) {
        data = get_weather_data();
        print_weather(data);

        // Simulate wind speed
        if (rand() % 100 < WIND_SPEED) {
            printf("Wind blowing at %d kilometers per hour\n", WIND_SPEED);
        }

        // Simulate rain
        if (rand() % 100 < 50) {
            printf("Rain falling\n");
        }

        // Simulate thunderstorm
        if (rand() % 100 < 20) {
            printf("Thunderstorm detected\n");
        }

        sleep(1);
    }

    return 0;
}