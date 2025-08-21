//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIND_SPEED 5
#define PRESSURE_MIN 900
#define PRESSURE_MAX 1000
#define TEMP_MIN 0
#define TEMP_MAX 30
#define HUMIDITY_MIN 20
#define HUMIDITY_MAX 80
#define RAIN_CHANCE 20

typedef struct {
    float temperature;
    float humidity;
    float windSpeed;
    float pressure;
    int rain;
} weather_data;

weather_data generate_weather() {
    weather_data w;
    w.temperature = (float)(rand() % (TEMP_MAX - TEMP_MIN) + TEMP_MIN) / 10;
    w.humidity = (float)(rand() % (HUMIDITY_MAX - HUMIDITY_MIN) + HUMIDITY_MIN) / 10;
    w.windSpeed = (float)(rand() % (WIND_SPEED * 2 - WIND_SPEED) + WIND_SPEED) / 10;
    w.pressure = (float)(rand() % (PRESSURE_MAX - PRESSURE_MIN) + PRESSURE_MIN) / 10;
    w.rain = (rand() % RAIN_CHANCE) ? 1 : 0;
    return w;
}

void print_weather(weather_data w) {
    printf("Weather: \n");
    printf("Temperature: %2.1f°C\n", w.temperature);
    printf("Humidity: %2.1f%%\n", w.humidity);
    printf("Wind Speed: %2.1f m/s\n", w.windSpeed);
    printf("Pressure: %2.1f hPa\n", w.pressure);
    printf("Rain: %s\n", w.rain ? "Yes" : "No");
}

int main() {
    weather_data w;
    int i;

    for (i = 0; i < 1000; i++) {
        w = generate_weather();
        print_weather(w);
        sleep(1); // for simulation purposes
    }

    return 0;
}