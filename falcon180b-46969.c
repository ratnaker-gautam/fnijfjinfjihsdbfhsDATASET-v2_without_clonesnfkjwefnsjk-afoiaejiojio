//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100

// Define a structure to hold city data
typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
    int pressure;
} City;

// Function to generate random weather data within a range
void generateRandomWeather(City *city, int min_temp, int max_temp, int min_hum, int max_hum, int min_wind, int max_wind, int min_press, int max_press) {
    city->temperature = rand() % (max_temp - min_temp + 1) + min_temp;
    city->humidity = rand() % (max_hum - min_hum + 1) + min_hum;
    city->wind_speed = rand() % (max_wind - min_wind + 1) + min_wind;
    city->pressure = rand() % (max_press - min_press + 1) + min_press;
}

// Function to print weather data for a single city
void printWeather(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
    printf("Wind Speed: %d\n", city.wind_speed);
    printf("Pressure: %d\n\n", city.pressure);
}

// Function to print weather data for all cities
void printAllWeather(City cities[], int num_cities) {
    for(int i = 0; i < num_cities; i++) {
        printWeather(cities[i]);
    }
}

// Main function to simulate weather for multiple cities
int main() {
    srand(time(NULL));

    // Initialize city data
    City cities[MAX_CITIES];
    for(int i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature = 0;
        cities[i].humidity = 0;
        cities[i].wind_speed = 0;
        cities[i].pressure = 0;
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Simulate weather for each city
    for(int i = 0; i < MAX_CITIES; i++) {
        generateRandomWeather(&cities[i], 0, 100, 0, 100, 0, 100, 0, 100);
    }

    // Print weather data for all cities
    printAllWeather(cities, MAX_CITIES);

    return 0;
}