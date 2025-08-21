//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10

typedef struct {
    int day;
    float temperature;  // in degrees Celsius
    float humidity;     // in percentage
    float windSpeed;    // in km/h
} Weather;

void generateWeatherData(Weather *weather) {
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % 361) / 10.0 - 20.0; // Temperature from -20.0 to 30.0
        weather[i].humidity = rand() % 101;  // Humidity from 0% to 100%
        weather[i].windSpeed = (rand() % 101) / 10.0; // Wind speed from 0.0 to 10.0 km/h
    }
}

void printWeatherData(Weather *weather) {
    printf("\nWeather Data for the next %d days:\n", DAYS);
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (km/h)\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n",
            weather[i].day,
            weather[i].temperature,
            weather[i].humidity,
            weather[i].windSpeed);
    }
}

void calculateStatistics(Weather *weather, float *avgTemp, float *avgHumidity, float *avgWindSpeed) {
    float totalTemp = 0.0, totalHumidity = 0.0, totalWindSpeed = 0.0;
    
    for (int i = 0; i < DAYS; i++) {
        totalTemp += weather[i].temperature;
        totalHumidity += weather[i].humidity;
        totalWindSpeed += weather[i].windSpeed;
    }

    *avgTemp = totalTemp / DAYS;
    *avgHumidity = totalHumidity / DAYS;
    *avgWindSpeed = totalWindSpeed / DAYS;
}

void displayStatistics(float avgTemp, float avgHumidity, float avgWindSpeed) {
    printf("\nWeather Statistics:\n");
    printf("Average Temperature: %.2f °C\n", avgTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
    printf("Average Wind Speed: %.2f km/h\n", avgWindSpeed);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather weather[DAYS];
    float avgTemp, avgHumidity, avgWindSpeed;

    generateWeatherData(weather);
    printWeatherData(weather);
    calculateStatistics(weather, &avgTemp, &avgHumidity, &avgWindSpeed);
    displayStatistics(avgTemp, avgHumidity, avgWindSpeed);

    return 0;
}