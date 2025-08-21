//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

// Function prototypes
void generateWeather(char weather[][10]);
void displayWeather(char weather[][10]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Array to hold the weather data for a week
    char weather[DAYS_IN_WEEK][10];

    // Generating the weather
    generateWeather(weather);

    // Displaying the weather
    displayWeather(weather);

    return 0;
}

// Function to generate random weather for a week
void generateWeather(char weather[][10]) {
    const char *weatherConditions[] = {"Sunny", "Rainy", "Snowy"};
    
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        int randomIndex = rand() % 3; // Get a random index between 0 and 2
        snprintf(weather[i], sizeof(weather[i]), "%s", weatherConditions[randomIndex]);
    }
}

// Function to display the weather for each day of the week
void displayWeather(char weather[][10]) {
    const char *daysOfWeek[] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    printf("🌤️ Welcome to the Exciting Weather Simulation! 🌧️\n\n");
    printf("Here's the forecast for the upcoming week:\n\n");

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("%s: %s\n", daysOfWeek[i], weather[i]);
    }

    printf("\n🎉 Enjoy the week, and remember to dress accordingly! 🎉\n");
}