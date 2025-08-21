//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
// Weather Simulation in C
// Enthusiastic Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random temperature
float generate_temperature(float min_temp, float max_temp) {
    return (rand() % (int)((max_temp - min_temp) * 100)) / 100.0 + min_temp;
}

// Function to generate random precipitation
float generate_precipitation(float min_precip, float max_precip) {
    return (rand() % (int)((max_precip - min_precip) * 100)) / 100.0 + min_precip;
}

// Function to generate random humidity
float generate_humidity(float min_humid, float max_humid) {
    return (rand() % (int)((max_humid - min_humid) * 100)) / 100.0 + min_humid;
}

// Function to generate random wind speed
float generate_wind_speed(float min_speed, float max_speed) {
    return (rand() % (int)((max_speed - min_speed) * 100)) / 100.0 + min_speed;
}

// Function to generate random weather event
void generate_weather_event(float temperature, float precipitation, float humidity, float wind_speed) {
    printf("Weather Event: ");
    printf("Temperature: %.2f, ", temperature);
    printf("Precipitation: %.2f, ", precipitation);
    printf("Humidity: %.2f, ", humidity);
    printf("Wind Speed: %.2f\n", wind_speed);
}

int main() {
    srand(time(NULL));

    // Define the weather simulation parameters
    float min_temp = 20.0;
    float max_temp = 30.0;
    float min_precip = 0.0;
    float max_precip = 2.0;
    float min_humid = 0.5;
    float max_humid = 0.8;
    float min_speed = 0.0;
    float max_speed = 10.0;

    // Generate random weather events
    for (int i = 0; i < 10; i++) {
        float temperature = generate_temperature(min_temp, max_temp);
        float precipitation = generate_precipitation(min_precip, max_precip);
        float humidity = generate_humidity(min_humid, max_humid);
        float wind_speed = generate_wind_speed(min_speed, max_speed);
        generate_weather_event(temperature, precipitation, humidity, wind_speed);
    }

    return 0;
}