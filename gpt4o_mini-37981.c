//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_DAYS 7

typedef struct {
    char description[20];
    float temperature;
    float humidity;
    float wind_speed;
} Weather;

void generateWeather(Weather *weather) {
    const char *descriptions[] = {
        "Sunny", "Cloudy", "Rainy", "Snowy", "Windy", "Thunderstorms", "Foggy"
    };

    // Seed random number generator
    srand(time(NULL));

    // Generate daily weather
    for (int i = 0; i < NUM_DAYS; i++) {
        strcpy(weather[i].description, descriptions[rand() % 7]);
        weather[i].temperature = (rand() % 41) - 10; // Temperature between -10 and 30
        weather[i].humidity = (rand() % 101); // Humidity between 0 and 100
        weather[i].wind_speed = (rand() % 51); // Wind speed between 0 and 50
    }
}

void printWeather(const Weather *weather) {
    printf("Weather Forecast for the Next %d Days:\n", NUM_DAYS);
    printf("Day\tDescription\tTemperature (C)\tHumidity (%%)\tWind Speed (km/h)\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%s\t\t%.1f\t\t\t%.1f\t\t%.1f\n", 
                i + 1, weather[i].description, 
                weather[i].temperature, weather[i].humidity, weather[i].wind_speed);
    }
}

void saveWeatherToFile(const Weather *weather, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(file, "Weather Forecast for the Next %d Days:\n", NUM_DAYS);
    fprintf(file, "Day,Description,Temperature (C),Humidity (%%),Wind Speed (km/h)\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        fprintf(file, "%d,%s,%.1f,%.1f,%.1f\n", 
                i + 1, weather[i].description, 
                weather[i].temperature, weather[i].humidity, weather[i].wind_speed);
    }
    fclose(file);
    printf("Weather data saved to %s\n", filename);
}

int main() {
    Weather weather[NUM_DAYS];

    generateWeather(weather);
    printWeather(weather);

    char filename[50];
    printf("Enter filename to save the weather data (e.g. weather.csv): ");
    scanf("%49s", filename);

    saveWeatherToFile(weather, filename);

    return 0;
}