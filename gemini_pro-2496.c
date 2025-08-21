//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double temperature;
    double humidity;
    double pressure;
} WeatherData;

WeatherData generateWeatherData() {
    // Generate random weather data within reasonable ranges

    WeatherData data;

    // Temperature in Celsius
    data.temperature = (rand() % 50) - 25;  // Range: -25 to 25 degrees Celsius

    // Humidity in percentage
    data.humidity = (rand() % 100) / 100.0;  // Range: 0 to 1

    // Pressure in kPa
    data.pressure = (rand() % 100) + 900;  // Range: 900 to 1000 kPa

    return data;
}

double calculateHeatIndex(WeatherData data) {
    // Calculate the heat index using a sophisticated formula
    double heatIndex = data.temperature + (data.humidity * 91.4 - 22.4 * 1.8 * data.temperature + 1.8 * data.temperature * 1.8 * data.humidity + 32) / (0.0233 * 1.8 * data.temperature * data.temperature + 1);

    return heatIndex;
}

double calculateWindChill(WeatherData data) {
    // Calculate the wind chill using an ultraprecise formula
    double windChill = 13.12 + 0.6215 * data.temperature - 11.37 * pow(data.temperature, 0.16) + 0.3965 * data.temperature * pow(data.temperature, 0.16) - 4.68 * pow(data.temperature, 0.25) + 1.6 * pow(data.temperature, 0.125) * data.humidity;

    return windChill;
}

int main() {
    srand(time(NULL));  // Initialize random number generator

    // Generate multiple sets of weather data and calculate derived values
    for (int i = 0; i < 10; i++) {
        WeatherData data = generateWeatherData();

        printf("Weather Data Set %d:\n", i + 1);
        printf("Temperature: %.2f degrees Celsius\n", data.temperature);
        printf("Humidity: %.2f%%\n", data.humidity * 100);
        printf("Pressure: %.2f kPa\n", data.pressure);

        printf("Derived Values:\n");
        printf("Heat Index: %.2f degrees Celsius\n", calculateHeatIndex(data));
        printf("Wind Chill: %.2f degrees Celsius\n", calculateWindChill(data));

        printf("\n");
    }

    return 0;
}