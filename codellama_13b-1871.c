//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: excited
// Weather Simulation Program
// Written in C with an excited style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random temperature between 0 and 100
int get_temperature() {
    return rand() % 100;
}

// Function to generate a random precipitation percentage between 0 and 100
int get_precipitation() {
    return rand() % 100;
}

// Function to generate a random wind speed between 0 and 100
int get_wind_speed() {
    return rand() % 100;
}

// Function to generate a random humidity percentage between 0 and 100
int get_humidity() {
    return rand() % 100;
}

// Function to generate a random weather condition based on the temperature, precipitation, wind speed, and humidity
char* get_weather_condition(int temp, int precip, int wind, int humid) {
    if (temp <= 0) {
        return "Freezing";
    } else if (temp >= 50) {
        return "Scorching";
    } else if (precip >= 80) {
        return "Rainy";
    } else if (wind >= 80) {
        return "Windy";
    } else if (humid <= 20) {
        return "Sunny";
    } else {
        return "Cloudy";
    }
}

// Main function to run the weather simulation
int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate a random temperature, precipitation, wind speed, and humidity
    int temperature = get_temperature();
    int precipitation = get_precipitation();
    int wind_speed = get_wind_speed();
    int humidity = get_humidity();

    // Generate a random weather condition based on the temperature, precipitation, wind speed, and humidity
    char* weather_condition = get_weather_condition(temperature, precipitation, wind_speed, humidity);

    // Print the weather condition
    printf("Today's weather is %s!\n", weather_condition);

    return 0;
}