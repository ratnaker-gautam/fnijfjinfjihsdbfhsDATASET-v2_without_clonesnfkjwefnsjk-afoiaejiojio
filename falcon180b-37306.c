//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MIN_TEMP -10
#define MAX_TEMP 40
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 20

// Define the struct for a weather station
typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} WeatherStation;

// Function to initialize the weather stations
void init_weather_stations(WeatherStation stations[], int size) {
    for (int i = 0; i < size; i++) {
        stations[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        stations[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
        stations[i].wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    }
}

// Function to print the weather data
void print_weather_data(WeatherStation stations[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Station %d: Temperature = %dC, Humidity = %d%%%, Wind Speed = %d km/h\n", i + 1, stations[i].temperature, stations[i].humidity, stations[i].wind_speed);
    }
}

// Function to simulate the weather changes
void simulate_weather(WeatherStation stations[], int size, int duration) {
    srand(time(NULL));
    for (int i = 0; i < duration; i++) {
        for (int j = 0; j < size; j++) {
            stations[j].temperature += rand() % 3 - 1; // Randomly change the temperature by -1, 0 or 1 degree
            stations[j].humidity += rand() % 3 - 1; // Randomly change the humidity by -1, 0 or 1 percent
            stations[j].wind_speed += rand() % 3 - 1; // Randomly change the wind speed by -1, 0 or 1 km/h
        }
    }
}

int main() {
    // Initialize the weather stations
    WeatherStation stations[SIZE];
    init_weather_stations(stations, SIZE);

    // Print the initial weather data
    printf("Initial Weather Data:\n");
    print_weather_data(stations, SIZE);

    // Simulate the weather changes for 10 days
    simulate_weather(stations, SIZE, 10);

    // Print the final weather data
    printf("\nFinal Weather Data:\n");
    print_weather_data(stations, SIZE);

    return 0;
}