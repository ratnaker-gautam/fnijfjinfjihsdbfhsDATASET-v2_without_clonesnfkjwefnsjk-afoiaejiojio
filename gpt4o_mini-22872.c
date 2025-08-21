//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10

typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
} WeatherData;

void generateWeatherData(WeatherData *weather, int days);
void displayWeatherData(const WeatherData *weather, int days);
void saveWeatherDataToFile(const WeatherData *weather, int days, const char *filename);

int main() {
    WeatherData weather[DAYS];
    srand(time(NULL));  // Seed the random number generator

    generateWeatherData(weather, DAYS);
    displayWeatherData(weather, DAYS);
    saveWeatherDataToFile(weather, DAYS, "weather_data.txt");

    return 0;
}

void generateWeatherData(WeatherData *weather, int days) {
    for (int i = 0; i < days; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % 351 - 100) / 10.0; // -10C to 35C
        weather[i].humidity = rand() % 101; // 0% to 100%
        weather[i].windSpeed = rand() % 101; // 0 km/h to 100 km/h
    }
}

void displayWeatherData(const WeatherData *weather, int days) {
    printf("Weather Data for %d Days:\n", days);
    printf("Day\tTemperature (C)\tHumidity (%%)\tWind Speed (km/h)\n");
    printf("-----------------------------------------------------\n");
    
    for (int i = 0; i < days; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n", 
               weather[i].day, 
               weather[i].temperature, 
               weather[i].humidity, 
               weather[i].windSpeed);
    }
}

void saveWeatherDataToFile(const WeatherData *weather, int days, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing. Exiting...\n");
        exit(1);
    }

    fprintf(file, "Weather Data for %d Days:\n", days);
    fprintf(file, "Day,Temperature (C),Humidity (%%),Wind Speed (km/h)\n");
    
    for (int i = 0; i < days; i++) {
        fprintf(file, "%d,%.1f,%.1f,%.1f\n", 
                weather[i].day, 
                weather[i].temperature, 
                weather[i].humidity, 
                weather[i].windSpeed);
    }
    
    fclose(file);
    printf("Weather data successfully saved to %s\n", filename);
}