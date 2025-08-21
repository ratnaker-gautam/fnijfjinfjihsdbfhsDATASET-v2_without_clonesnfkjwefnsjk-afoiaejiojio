//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WIND_SPEED 50
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -30

int main() {
    // Initialize random number generator
    srand(time(0));

    // Create an array of wind speed values
    int windSpeeds[MAX_WIND_SPEED];

    // Set up the wind speed array
    for (int i = 0; i < MAX_WIND_SPEED; i++) {
        windSpeeds[i] = i;
    }

    // Generate random wind speeds
    for (int i = 0; i < MAX_WIND_SPEED; i++) {
        int randomWindSpeed = rand() % MAX_WIND_SPEED;
        windSpeeds[i] = randomWindSpeed;
    }

    // Print wind speeds
    printf("Wind Speeds:\n");
    for (int i = 0; i < MAX_WIND_SPEED; i++) {
        printf("%d\t", windSpeeds[i]);
    }
    printf("\n");

    // Create an array of temperature values
    int temperatures[MAX_TEMPERATURE];

    // Set up the temperature array
    for (int i = 0; i < MAX_TEMPERATURE; i++) {
        temperatures[i] = i;
    }

    // Generate random temperatures
    for (int i = 0; i < MAX_TEMPERATURE; i++) {
        int randomTemperature = rand() % MAX_TEMPERATURE;
        temperatures[i] = randomTemperature;
    }

    // Print temperatures
    printf("Temperatures:\n");
    for (int i = 0; i < MAX_TEMPERATURE; i++) {
        printf("%d\t", temperatures[i]);
    }
    printf("\n");

    // Calculate average wind speed and temperature
    int averageWindSpeed = 0;
    int averageTemperature = 0;

    for (int i = 0; i < MAX_WIND_SPEED; i++) {
        averageWindSpeed += windSpeeds[i];
    }

    for (int i = 0; i < MAX_TEMPERATURE; i++) {
        averageTemperature += temperatures[i];
    }

    averageWindSpeed /= MAX_WIND_SPEED;
    averageTemperature /= MAX_TEMPERATURE;

    // Print average wind speed and temperature
    printf("Average Wind Speed: %.2f\n", averageWindSpeed);
    printf("Average Temperature: %.2f\n", averageTemperature);

    return 0;
}