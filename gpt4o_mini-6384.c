//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10

typedef struct {
    float temperature; // in Celsius
    float humidity;    // in percentage
    float precipitation; // in mm
} Weather;

void generateWeather(Weather* weather) {
    weather->temperature = ((rand() % 401) - 200) / 10.0; // generates temperature from -20.0 to 20.0
    weather->humidity = rand() % 101; // generates humidity from 0 to 100%
    weather->precipitation = ((rand() % 201) / 10.0); // generates precipitation from 0 to 20.0 mm
}

void printWeatherReport(Weather* weather, int day) {
    printf("Day %2d:\n", day + 1);
    printf("  Temperature: %.1f °C\n", weather[day].temperature);
    printf("  Humidity: %.1f%%\n", weather[day].humidity);
    printf("  Precipitation: %.1f mm\n", weather[day].precipitation);
    printf("  ---------------------\n");
}

const char* getWeatherAdvice(float temperature, float humidity, float precipitation) {
    if (precipitation > 10) {
        return "Take an umbrella!";
    } else if (temperature < 0) {
        return "Bundle up, it's cold!";
    } else if (humidity > 70) {
        return "It's quite humid today!";
    } else {
        return "The weather is pleasant.";
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather weather[DAYS];

    // Generate weather for the defined number of days
    for (int i = 0; i < DAYS; i++) {
        generateWeather(&weather[i]);
    }

    printf("Weather Forecast for the Next %d Days:\n", DAYS);
    printf("===============================\n");

    // Print each day's weather and advice
    for (int i = 0; i < DAYS; i++) {
        printWeatherReport(weather, i);
        printf("  Advice: %s\n", getWeatherAdvice(weather[i].temperature, weather[i].humidity, weather[i].precipitation));
    }

    printf("===============================\n");
    
    return 0;
}