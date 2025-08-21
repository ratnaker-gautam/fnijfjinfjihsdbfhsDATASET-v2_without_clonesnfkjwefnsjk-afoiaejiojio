//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants for weather elements
#define MAX_TEMP 40
#define MIN_TEMP 10
#define MAX_WIND_SPEED 20
#define MIN_WIND_SPEED 5
#define MAX_PRECIPITATION 10
#define MIN_PRECIPITATION 0

// Define weather elements as arrays of integers
int temperature[5];
int windSpeed[5];
int precipitation[5];

// Define a struct to represent the weather
struct weather {
    int temperature;
    int windSpeed;
    int precipitation;
};

// Define a function to generate random weather elements
void generateWeather() {
    int i;
    for (i = 0; i < 5; i++) {
        temperature[i] = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        windSpeed[i] = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED) + MIN_WIND_SPEED;
        precipitation[i] = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION) + MIN_PRECIPITATION;
    }
}

// Define a function to print the weather
void printWeather() {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d", temperature[i]);
        printf(" degrees Celsius, ");
        printf("%d", windSpeed[i]);
        printf(" miles per hour, ");
        printf("%d", precipitation[i]);
        printf(" inches\n");
    }
}

// Define the main function
int main() {
    srand(time(NULL));
    generateWeather();
    printWeather();
    return 0;
}