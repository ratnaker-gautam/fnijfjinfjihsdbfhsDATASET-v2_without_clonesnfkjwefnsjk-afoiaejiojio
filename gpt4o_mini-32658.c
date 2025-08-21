//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define WEATHER_TYPES 5

// Enum to represent weather types
enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    WINDY
};

// Structure to hold daily weather data
struct WeatherData {
    int day;
    enum Weather weatherType;
    float temperature;
    float humidity;
};

// Function to generate random weather data
void generateWeatherData(struct WeatherData *data) {
    for (int i = 0; i < MAX_DAYS; i++) {
        data[i].day = i + 1;
        data[i].weatherType = rand() % WEATHER_TYPES;
        data[i].temperature = (float)(rand() % 41); // Temperature from 0 to 40 degrees Celsius
        data[i].humidity = (float)(rand() % 101);   // Humidity from 0% to 100%
    }
}

// Function to display the weather data
void displayWeatherData(struct WeatherData *data) {
    printf("Weather Forecast for the Month:\n");
    printf("Day\tWeather\t\tTemperature (C)\tHumidity (%%)\n");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < MAX_DAYS; i++) {
        char *weatherString;
        switch (data[i].weatherType) {
            case SUNNY: weatherString = "Sunny"; break;
            case CLOUDY: weatherString = "Cloudy"; break;
            case RAINY: weatherString = "Rainy"; break;
            case SNOWY: weatherString = "Snowy"; break;
            case WINDY: weatherString = "Windy"; break;
        }
        printf("%d\t%-10s\t%.1f\t\t%.0f\n", data[i].day, weatherString, data[i].temperature, data[i].humidity);
    }
}

// Function to calculate average temperature and humidity
void calculateAverages(struct WeatherData *data, float *avgTemp, float *avgHumidity) {
    float totalTemp = 0.0;
    float totalHumidity = 0.0;

    for (int i = 0; i < MAX_DAYS; i++) {
        totalTemp += data[i].temperature;
        totalHumidity += data[i].humidity;
    }

    *avgTemp = totalTemp / MAX_DAYS;
    *avgHumidity = totalHumidity / MAX_DAYS;
}

int main() {
    struct WeatherData weatherData[MAX_DAYS];
    float averageTemperature, averageHumidity;

    srand(time(NULL)); // Seed the random number generator

    generateWeatherData(weatherData);
    displayWeatherData(weatherData);
    
    calculateAverages(weatherData, &averageTemperature, &averageHumidity);
    
    printf("--------------------------------------------------------\n");
    printf("Average Temperature for the Month: %.1f°C\n", averageTemperature);
    printf("Average Humidity for the Month: %.1f%%\n", averageHumidity);

    // Analyzing weather patterns
    int sunnyDays = 0, rainyDays = 0, snowyDays = 0, cloudyDays = 0, windyDays = 0;

    for (int i = 0; i < MAX_DAYS; i++) {
        switch (weatherData[i].weatherType) {
            case SUNNY: sunnyDays++; break;
            case RAINY: rainyDays++; break;
            case SNOWY: snowyDays++; break;
            case CLOUDY: cloudyDays++; break;
            case WINDY: windyDays++; break;
        }
    }

    printf("--------------------------------------------------------\n");
    printf("Total Days of Different Weather Patterns:\n");
    printf("Sunny Days: %d\n", sunnyDays);
    printf("Rainy Days: %d\n", rainyDays);
    printf("Snowy Days: %d\n", snowyDays);
    printf("Cloudy Days: %d\n", cloudyDays);
    printf("Windy Days: %d\n", windyDays);

    return 0;
}