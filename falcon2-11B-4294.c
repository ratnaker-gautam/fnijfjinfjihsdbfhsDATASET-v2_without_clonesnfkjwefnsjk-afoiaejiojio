//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <time.h>

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Define the weather conditions
    int temperature = 25;
    int humidity = 60;
    int windSpeed = 10;
    int precipitation = rand() % 10 + 1;

    // Print out the weather forecast
    printf("It's a beautiful day outside!\n");
    printf("The temperature is %d degrees Celsius.\n", temperature);
    printf("The humidity is %d percent.\n", humidity);
    printf("The wind speed is %d km/h.\n", windSpeed);
    printf("There's a %d percent chance of rain.\n", precipitation);

    // Wait for a random amount of time
    sleep(rand() % 60 + 1);

    // Check if it's raining
    if (precipitation > 0) {
        printf("It's raining!\n");
        sleep(rand() % 30 + 1);
    }

    // Check if it's windy
    if (windSpeed > 0) {
        printf("It's a bit windy out there.\n");
        sleep(rand() % 15 + 1);
    }

    // Check if it's cold
    if (temperature < 10) {
        printf("It's a bit chilly out there.\n");
        sleep(rand() % 10 + 1);
    }

    // Check if it's hot
    if (temperature > 30) {
        printf("It's a bit hot out there.\n");
        sleep(rand() % 10 + 1);
    }

    // Check if it's sunny
    if (humidity < 80 && precipitation == 0) {
        printf("It's a sunny day!\n");
        sleep(rand() % 10 + 1);
    }

    // Check if it's cloudy
    if (humidity >= 80 && precipitation == 0) {
        printf("It's a bit cloudy out there.\n");
        sleep(rand() % 10 + 1);
    }

    // Check if it's stormy
    if (precipitation > 5) {
        printf("It's a stormy day!\n");
        sleep(rand() % 10 + 1);
    }

    return 0;
}