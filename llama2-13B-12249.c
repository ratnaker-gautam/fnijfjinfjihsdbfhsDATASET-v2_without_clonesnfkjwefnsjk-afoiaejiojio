//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0

typedef struct {
    int temperature;
    int humidity;
} weather_data_t;

weather_data_t get_weather() {
    int r = rand() % 100;
    if (r < 50) {
        return (weather_data_t) {
            .temperature = r * 2 - 10,
            .humidity = r * 3 - 5
        };
    } else {
        return (weather_data_t) {
            .temperature = r * 2 + 10,
            .humidity = r * 3 + 5
        };
    }
}

void print_weather(weather_data_t data) {
    printf("Weather: ");
    if (data.temperature >= MIN_TEMP && data.temperature <= MAX_TEMP) {
        printf("Temperature: %d degrees Celsius\n", data.temperature);
    } else {
        printf("Temperature: %d degrees Fahrenheit\n", data.temperature * 9 / 5 + 32);
    }
    printf("Humidity: %d percentage\n", data.humidity);
}

int main() {
    srand(time(NULL));

    weather_data_t data = get_weather();
    print_weather(data);

    do {
        data = get_weather();
        print_weather(data);
    } while (1);

    return 0;
}