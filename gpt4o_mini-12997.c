//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

// Function to generate weather conditions
const char* getWeatherCondition() {
    int condition = rand() % 3; // Generates a number from 0 to 2
    switch (condition) {
        case 0: return "Sunny";
        case 1: return "Rainy";
        case 2: return "Cloudy";
        default: return "Unknown"; // Fallback in case of an unexpected error
    }
}

// Function to greet the user
void greetUser() {
    printf("Welcome to your peaceful weather forecast!\n");
    printf("Let's take a calm look at the weather for the upcoming week...\n\n");
}

// Function to display the weekly weather forecast
void displayWeatherForecast(const char forecast[DAYS_IN_WEEK][10]) {
    printf("Here is the weather forecast for the week:\n");
    printf("--------------------------------------\n");
    for (int day = 0; day < DAYS_IN_WEEK; day++) {
        printf("Day %d: %s\n", day + 1, forecast[day]);
    }
    printf("--------------------------------------\n");
    printf("Enjoy each day's unique beauty!\n");
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Array to hold the weather of each day
    char weatherForecast[DAYS_IN_WEEK][10];

    // Greet the user
    greetUser();

    // Generate the weather for each day of the week
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        snprintf(weatherForecast[i], sizeof(weatherForecast[i]), "%s", getWeatherCondition());
    }

    // Display the weather forecast
    displayWeatherForecast(weatherForecast);

    // Farewell message
    printf("\nThank you for using the weather simulator. Stay serene!\n");

    return 0;
}