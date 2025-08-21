//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 24

// Define the possible weather conditions
#define CLEAR 0
#define RAIN 1
#define SNOW 2
#define CLOUDY 3

// Define the weather data struct
typedef struct {
    int condition; // weather condition (CLEAR, RAIN, SNOW, CLOUDY)
    int temperature; // temperature in Celsius
    int humidity; // humidity as a percentage
} weather_data_t;

// Define an array to store the weather data
weather_data_t weather_data[4];

// Function to generate random weather data
void generate_weather_data(void) {
    int i;
    for (i = 0; i < 4; i++) {
        weather_data[i].condition = (rand() % 4) + 1; // 0-3, 0=CLEAR, 1=RAIN, 2=SNOW, 3=CLOUDY
        weather_data[i].temperature = (rand() % 20) - 10; // -10 to 10, in Celsius
        weather_data[i].humidity = (rand() % 100) + 1; // 1-100, as a percentage
    }
}

// Function to print the weather data
void print_weather_data(void) {
    int i;
    for (i = 0; i < 4; i++) {
        printf("%d: %s, %d°C, %d%%\n", i + 1, weather_data[i].condition == CLEAR ? "Clear" : weather_data[i].condition == RAIN ? "Rain" : weather_data[i].condition == SNOW ? "Snow" : "Cloudy", weather_data[i].temperature, weather_data[i].humidity);
    }
}

// Main program
int main(void) {
    // Generate the weather data
    generate_weather_data();

    // Print the weather data
    print_weather_data();

    return 0;
}