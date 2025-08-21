//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to generate random weather conditions
int generateWeather() {
    int weatherType = rand() % 3; // 0 = sunny, 1 = cloudy, 2 = rainy
    return weatherType;
}

// Function to print weather conditions
void printWeather(int weatherType) {
    switch (weatherType) {
        case 0:
            printf("The weather is sunny.\n");
            break;
        case 1:
            printf("The weather is cloudy.\n");
            break;
        case 2:
            printf("The weather is rainy.\n");
            break;
        default:
            printf("Invalid weather type.\n");
            break;
    }
}

// Function to calculate wind speed and direction
void calculateWind(double latitude, double longitude, double airPressure, double temperature, double humidity, double *windSpeed, double *windDirection) {
    // Formula to calculate wind speed and direction based on latitude, longitude, air pressure, temperature, and humidity
    *windSpeed = sqrt(pow(latitude, 2) + pow(longitude, 2) + pow(airPressure, 2) + pow(temperature, 2) + pow(humidity, 2)) / 5.0;
    *windDirection = atan2(sin(latitude * PI / 180.0), cos(latitude * PI / 180.0)) * 180 / PI;
}

// Function to simulate weather conditions
void simulateWeather(double latitude, double longitude, double airPressure, double temperature, double humidity, int weatherType, double windSpeed, double windDirection) {
    printf("The weather in (%lf, %lf) is %s.\n", latitude, longitude, weatherType == 0? "sunny" : weatherType == 1? "cloudy" : "rainy");
    printf("Wind speed: %lf m/s\n", windSpeed);
    printf("Wind direction: %lf degrees\n", windDirection);
}

int main() {
    srand(time(NULL)); // Initialize random seed with current time

    // User inputs
    double latitude, longitude;
    printf("Enter latitude and longitude (in degrees): ");
    scanf("%lf %lf", &latitude, &longitude);

    double airPressure, temperature, humidity;
    printf("Enter air pressure (in hPa), temperature (in K), and humidity (in %): ");
    scanf("%lf %lf %lf", &airPressure, &temperature, &humidity);

    // Simulate weather conditions
    int weatherType = generateWeather();
    double windSpeed, windDirection;
    calculateWind(latitude, longitude, airPressure, temperature, humidity, &windSpeed, &windDirection);
    simulateWeather(latitude, longitude, airPressure, temperature, humidity, weatherType, windSpeed, windDirection);

    return 0;
}