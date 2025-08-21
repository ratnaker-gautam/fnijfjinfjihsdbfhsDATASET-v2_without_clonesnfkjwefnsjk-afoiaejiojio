//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    int temperature; // in Celsius
    int humidity;    // in percentage
    char condition[15]; // "Sunny", "Rainy", "Cloudy", "Snowy"
} Weather;

void generate_weather(Weather* w) {
    // Seed the random number generator
    srand(time(NULL));

    for (int i = 0; i < NUM_DAYS; i++) {
        w[i].day = i + 1;
        w[i].temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
        w[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

        // Randomly assign weather condition based on temperature and humidity
        if (w[i].temperature > 30 && w[i].humidity < 60) {
            snprintf(w[i].condition, sizeof(w[i].condition), "Sunny");
        } else if (w[i].temperature < 0) {
            snprintf(w[i].condition, sizeof(w[i].condition), "Snowy");
        } else if (w[i].humidity > 70) {
            snprintf(w[i].condition, sizeof(w[i].condition), "Rainy");
        } else {
            snprintf(w[i].condition, sizeof(w[i].condition), "Cloudy");
        }
    }
}

void display_weather(const Weather* w) {
    printf("Weather Forecast for the Next %d Days:\n", NUM_DAYS);
    printf("--------------------------------------------------\n");
    printf("| Day | Temperature (°C) | Humidity (%%) | Condition |\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("| %3d | %17d | %13d | %9s |\n", 
            w[i].day, w[i].temperature, w[i].humidity, w[i].condition);
    }
    printf("--------------------------------------------------\n");
}

float calculate_average_temperature(const Weather* w) {
    float total_temp = 0;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_temp += w[i].temperature;
    }
    return total_temp / NUM_DAYS;
}

float calculate_average_humidity(const Weather* w) {
    float total_humidity = 0;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_humidity += w[i].humidity;
    }
    return total_humidity / NUM_DAYS;
}

void print_statistics(const Weather* w) {
    float avg_temp = calculate_average_temperature(w);
    float avg_humidity = calculate_average_humidity(w);

    printf("Weather Statistics:\n");
    printf("-------------------------------\n");
    printf("Average Temperature: %.2f °C\n", avg_temp);
    printf("Average Humidity: %.2f %%\n", avg_humidity);
}

int main() {
    Weather weather_data[NUM_DAYS];

    generate_weather(weather_data);
    display_weather(weather_data);
    print_statistics(weather_data);

    return 0;
}