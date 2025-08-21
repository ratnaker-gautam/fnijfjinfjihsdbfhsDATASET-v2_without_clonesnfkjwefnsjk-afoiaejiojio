//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WX_MAX 100
#define WX_MIN -50

// Structure to hold weather data
typedef struct {
    int temperature;
    int humidity;
    int pressure;
    int wind_speed;
    char weather_condition[20];
} weather_data_t;

// Function to generate random weather data
weather_data_t generate_weather() {
    int temperature = (rand() % 100) + WX_MIN;
    int humidity = (rand() % 100) + WX_MIN;
    int pressure = (rand() % 100) + WX_MIN;
    int wind_speed = (rand() % 100) + WX_MIN;
    char weather_condition[20];

    // Generate random weather condition
    if (temperature < 0) {
        strcpy(weather_condition, "Rainy");
    } else if (temperature > 20) {
        strcpy(weather_condition, "Sunny");
    } else {
        strcpy(weather_condition, "Cloudy");
    }

    return (weather_data_t) {
        .temperature = temperature,
        .humidity = humidity,
        .pressure = pressure,
        .wind_speed = wind_speed,
        .weather_condition = weather_condition
    };
}

int main() {
    srand(time(NULL));

    // Create a weather data struct
    weather_data_t weather = generate_weather();

    // Print the weather data
    printf("Weather Condition: %s\n", weather.weather_condition);
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Pressure: %d mbar\n", weather.pressure);
    printf("Wind Speed: %d km/h\n", weather.wind_speed);

    // Simulate weather for 10 minutes
    for (int i = 0; i < 600; i++) {
        // Update weather data
        weather = generate_weather();

        // Print the updated weather data
        printf("Weather Condition: %s\n", weather.weather_condition);
        printf("Temperature: %d degrees Celsius\n", weather.temperature);
        printf("Humidity: %d%%\n", weather.humidity);
        printf("Pressure: %d mbar\n", weather.pressure);
        printf("Wind Speed: %d km/h\n", weather.wind_speed);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}