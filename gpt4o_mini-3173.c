//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 10

// Define a structure to hold weather data
typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity; // as a percentage
    float windSpeed; // in km/h
} WeatherData;

// Function to generate random weather data
WeatherData generateWeatherData(int day) {
    WeatherData data;
    data.day = day;
    
    // Random temperature between -10 and 35 degrees Celsius
    data.temperature = (rand() % 461) / 10.0 - 10.0;

    // Random humidity between 20 and 100 percent
    data.humidity = (rand() % 81) + 20;

    // Random wind speed between 0 and 150 km/h
    data.windSpeed = (rand() % 151);

    return data;
}

// Function to display the weather data
void displayWeatherData(WeatherData data) {
    printf("Day: %d\n", data.day);
    printf("Temperature: %.1f °C\n", data.temperature);
    printf("Humidity: %.1f%%\n", data.humidity);
    printf("Wind Speed: %.1f km/h\n", data.windSpeed);
    printf("-----------------------------\n");
}

// Function to calculate average temperature
float calculateAverageTemperature(WeatherData* data, int days) {
    float totalTemp = 0.0;
    for (int i = 0; i < days; i++) {
        totalTemp += data[i].temperature;
    }
    return totalTemp / days;
}

// Function to calculate average humidity
float calculateAverageHumidity(WeatherData* data, int days) {
    float totalHumidity = 0.0;
    for (int i = 0; i < days; i++) {
        totalHumidity += data[i].humidity;
    }
    return totalHumidity / days;
}

// Function to calculate average wind speed
float calculateAverageWindSpeed(WeatherData* data, int days) {
    float totalWindSpeed = 0.0;
    for (int i = 0; i < days; i++) {
        totalWindSpeed += data[i].windSpeed;
    }
    return totalWindSpeed / days;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    WeatherData weatherData[NUM_DAYS];

    // Generate and display weather data for a period of NUM_DAYS
    for (int i = 0; i < NUM_DAYS; i++) {
        weatherData[i] = generateWeatherData(i + 1);
        displayWeatherData(weatherData[i]);
    }

    // Calculate and display averages
    float avgTemp = calculateAverageTemperature(weatherData, NUM_DAYS);
    float avgHumidity = calculateAverageHumidity(weatherData, NUM_DAYS);
    float avgWindSpeed = calculateAverageWindSpeed(weatherData, NUM_DAYS);

    printf("Average Temperature over %d days: %.1f °C\n", NUM_DAYS, avgTemp);
    printf("Average Humidity over %d days: %.1f%%\n", NUM_DAYS, avgHumidity);
    printf("Average Wind Speed over %d days: %.1f km/h\n", NUM_DAYS, avgWindSpeed);

    return 0;
}