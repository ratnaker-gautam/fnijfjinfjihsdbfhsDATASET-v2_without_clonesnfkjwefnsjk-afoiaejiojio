//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define global variables
int temperature;
int humidity;
int wind_speed;
int cloud_coverage;
int precipitation;

// Function to generate random weather conditions
void generate_weather() {
    int rand_temp = rand() % 101;
    int rand_hum = rand() % 101;
    int rand_wind = rand() % 101;
    int rand_cloud = rand() % 101;
    int rand_precip = rand() % 101;

    temperature = rand_temp;
    humidity = rand_hum;
    wind_speed = rand_wind;
    cloud_coverage = rand_cloud;
    precipitation = rand_precip;
}

// Function to display weather conditions
void display_weather() {
    printf("Current weather conditions:\n");
    printf("Temperature: %d degrees\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind speed: %d mph\n", wind_speed);
    printf("Cloud coverage: %d%%\n", cloud_coverage);
    printf("Precipitation: %d%% chance\n", precipitation);
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator with current time

    generate_weather(); // Generate initial weather conditions
    display_weather(); // Display initial weather conditions

    while (1) {
        generate_weather(); // Generate new weather conditions
        display_weather(); // Display new weather conditions
        sleep(5); // Wait 5 seconds before updating weather again
    }

    return 0;
}