//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 30
#define MAX_WEATHER_TYPES 5

const char* weather_types[MAX_WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy",
    "Snowy"
};

// Structure to hold weather data for each day
typedef struct {
    int day;
    const char* weather;
    int temperature;  // Temperature in Celsius
} Weather;

// Function to generate random weather data
void generate_weather(Weather* weather_data, int days) {
    srand(time(NULL));
    for (int i = 0; i < days; i++) {
        weather_data[i].day = i + 1;
        weather_data[i].weather = weather_types[rand() % MAX_WEATHER_TYPES];
        weather_data[i].temperature = (rand() % 41) - 10;  // Temperature between -10 and 30
    }
}

// Function to display weather data
void display_weather(const Weather* weather_data, int days) {
    printf("Weather Forecast for the Next %d Days:\n", days);
    printf("------------------------------------------------\n");
    printf("| Day | Weather | Temperature (°C) |\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < days; i++) {
        printf("| %3d | %-7s | %-18d |\n", 
               weather_data[i].day, 
               weather_data[i].weather, 
               weather_data[i].temperature);
    }
    printf("------------------------------------------------\n");
}

// Function to display summary of weather conditions
void display_summary(const Weather* weather_data, int days) {
    int sunny_days = 0, rainy_days = 0, stormy_days = 0, snowy_days = 0;

    for (int i = 0; i < days; i++) {
        if (strcmp(weather_data[i].weather, "Sunny") == 0) sunny_days++;
        if (strcmp(weather_data[i].weather, "Rainy") == 0) rainy_days++;
        if (strcmp(weather_data[i].weather, "Stormy") == 0) stormy_days++;
        if (strcmp(weather_data[i].weather, "Snowy") == 0) snowy_days++;
    }

    printf("\nWeather Summary:\n");
    printf("------------------------------------------------\n");
    printf("| Weather Type | Count |\n");
    printf("------------------------------------------------\n");
    printf("| Sunny        | %5d |\n", sunny_days);
    printf("| Cloudy       | %5d |\n", days - sunny_days - rainy_days - stormy_days - snowy_days); // Cloudy is remainder
    printf("| Rainy        | %5d |\n", rainy_days);
    printf("| Stormy       | %5d |\n", stormy_days);
    printf("| Snowy        | %5d |\n", snowy_days);
    printf("------------------------------------------------\n");
}

// Main function
int main() {
    Weather weather_data[MAX_DAYS];

    // Generate weather data for MAX_DAYS
    generate_weather(weather_data, MAX_DAYS);

    // Display the weather data
    display_weather(weather_data, MAX_DAYS);

    // Display the summary of weather types
    display_summary(weather_data, MAX_DAYS);

    return 0;
}