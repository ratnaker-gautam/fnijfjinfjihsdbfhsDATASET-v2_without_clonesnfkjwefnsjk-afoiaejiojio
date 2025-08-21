//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATION_LENGTH 20
#define MAX_WEATHER_CONDITIONS 5

// Structure to hold location and weather conditions
typedef struct {
    char location[MAX_LOCATION_LENGTH];
    int temperature;
    int humidity;
    int wind_speed;
    char precipitation[MAX_WEATHER_CONDITIONS][20];
} weather_data_t;

// Function to generate random weather conditions
void generate_weather(weather_data_t *data) {
    // Generate random temperature between 0 and 100
    data->temperature = rand() % 100;

    // Generate random humidity between 0 and 100
    data->humidity = rand() % 100;

    // Generate random wind speed between 0 and 100
    data->wind_speed = rand() % 100;

    // Generate random precipitation type (rain, snow, etc.)
    int precipitation_type = rand() % MAX_WEATHER_CONDITIONS;
    switch (precipitation_type) {
        case 0:
            strcpy(data->precipitation[0], "rain");
            break;
        case 1:
            strcpy(data->precipitation[0], "snow");
            break;
        case 2:
            strcpy(data->precipitation[0], "hail");
            break;
        default:
            strcpy(data->precipitation[0], "none");
            break;
    }
}

// Function to display weather conditions
void display_weather(weather_data_t *data) {
    printf("Current Weather Conditions for %s:\n", data->location);
    printf("Temperature: %d degrees Celsius\n", data->temperature);
    printf("Humidity: %d percent\n", data->humidity);
    printf("Wind Speed: %d kilometers per hour\n", data->wind_speed);
    printf("Precipitation: %s\n", data->precipitation[0]);
}

int main() {
    weather_data_t data;

    // Get location from user
    printf("Enter location: ");
    fgets(data.location, MAX_LOCATION_LENGTH, stdin);

    // Generate weather conditions
    generate_weather(&data);

    // Display weather conditions
    display_weather(&data);

    return 0;
}