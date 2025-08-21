//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
} WeatherData;

// Function to generate random float between min and max
float randomFloat(float min, float max) {
    return min + ((float) rand() / RAND_MAX) * (max - min);
}

// Function to generate weather data for a day
WeatherData generateWeather(int day) {
    WeatherData weather;
    weather.day = day;
    weather.temperature = randomFloat(-10.0, 40.0); // Temperature from -10 to 40 degrees Celsius
    weather.humidity = randomFloat(0.0, 100.0);     // Humidity from 0 to 100 percent
    weather.windSpeed = randomFloat(0.0, 30.0);      // Wind speed from 0 to 30 km/h
    return weather;
}

// Function to display weather data
void displayWeather(WeatherData weather) {
    printf("Day %d: ", weather.day);
    printf("Temperature: %.2f°C, Humidity: %.2f%%, Wind Speed: %.2f km/h\n",
           weather.temperature, weather.humidity, weather.windSpeed);
}

// Function to simulate a week's weather
void simulateWeather() {
    WeatherData weekWeather[DAYS];

    printf("Weather Forecast for the Week:\n");
    printf("---------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        weekWeather[i] = generateWeather(i + 1);
        displayWeather(weekWeather[i]);
    }

    printf("---------------------------------\n");
}

int main() {
    // Seed the random number generator
    srand(time(0));
    
    // Simulate the weather
    simulateWeather();
    
    return 0;
}