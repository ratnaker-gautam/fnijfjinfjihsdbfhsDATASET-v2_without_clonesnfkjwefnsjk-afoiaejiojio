//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Declare the weather array
    char weather[6][10] = {
        "Sunny",
        "Cloudy",
        "Rainy",
        "Snowy",
        "Windy",
        "Foggy"
    };

    // Declare the temperature array
    int temperature[6] = {
        20,
        15,
        10,
        5,
        0,
        -5
    };

    // Declare the precipitation array
    int precipitation[6] = {
        0,
        20,
        40,
        60,
        80,
        100
    };

    // Declare the wind speed array
    int wind_speed[6] = {
        0,
        5,
        10,
        15,
        20,
        25
    };

    // Declare the humidity array
    int humidity[6] = {
        0,
        20,
        40,
        60,
        80,
        100
    };

    // Declare the visibility array
    int visibility[6] = {
        100,
        80,
        60,
        40,
        20,
        0
    };

    // Get the current weather conditions
    int weather_index = rand() % 6;
    int temperature_index = rand() % 6;
    int precipitation_index = rand() % 6;
    int wind_speed_index = rand() % 6;
    int humidity_index = rand() % 6;
    int visibility_index = rand() % 6;

    // Print the weather conditions
    printf("The weather is %s.\n", weather[weather_index]);
    printf("The temperature is %d degrees Celsius.\n", temperature[temperature_index]);
    printf("The precipitation is %d percent.\n", precipitation[precipitation_index]);
    printf("The wind speed is %d kilometers per hour.\n", wind_speed[wind_speed_index]);
    printf("The humidity is %d percent.\n", humidity[humidity_index]);
    printf("The visibility is %d meters.\n", visibility[visibility_index]);

    return 0;
}