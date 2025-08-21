//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAYS 30
#define TEMP_MIN -10
#define TEMP_MAX 40
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

typedef struct {
    int day;
    float temperature;
    float humidity;
    char condition[10];
} Weather;

const char* weather_conditions[] = {"Sunny", "Rainy", "Stormy"};

float generate_temperature() {
    return (rand() % (TEMP_MAX - TEMP_MIN + 1)) + TEMP_MIN + (rand() % 100) / 100.0;
}

float generate_humidity() {
    return (rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1)) + HUMIDITY_MIN + (rand() % 100) / 100.0;
}

const char* generate_condition(float temperature, float humidity) {
    if (temperature > 30 && humidity < 50) {
        return weather_conditions[0]; // Sunny
    } else if (humidity > 70) {
        return weather_conditions[1]; // Rainy
    } else {
        return weather_conditions[2]; // Stormy
    }
}

void simulate_weather(Weather* forecast, int days) {
    for (int i = 0; i < days; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = generate_temperature();
        forecast[i].humidity = generate_humidity();
        strcpy(forecast[i].condition, generate_condition(forecast[i].temperature, forecast[i].humidity));
    }
}

void print_forecast(Weather* forecast, int days) {
    printf("Weather Forecast for the Next %d Days\n", days);
    printf("--------------------------------------------------\n");
    printf("Day\tTemperature\tHumidity\tCondition\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < days; i++) {
        printf("%d\t%.2f\t\t%.2f\t\t%s\n", 
                forecast[i].day,
                forecast[i].temperature,
                forecast[i].humidity,
                forecast[i].condition);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather forecast[DAYS];

    simulate_weather(forecast, DAYS);
    print_forecast(forecast, DAYS);

    return 0;
}