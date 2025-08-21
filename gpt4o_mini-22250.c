//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define MAX_TEMP 40
#define MIN_TEMP -10

// Structure to represent weather conditions
typedef struct {
    char condition[20];
    int temperature;
} Weather;

// Function to generate random temperature
int generate_random_temperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Function to get a random weather condition
const char* get_random_weather_condition() {
    const char *conditions[] = {
        "Sunny", "Rainy", "Cloudy", "Stormy", "Windy", "Snowy"
    };
    return conditions[rand() % (sizeof(conditions) / sizeof(conditions[0]))];
}

// Function to simulate a week of weather
void simulate_week_weather(Weather week_weather[DAYS_IN_WEEK]) {
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        snprintf(week_weather[i].condition, sizeof(week_weather[i].condition), "%s", 
                 get_random_weather_condition());
        week_weather[i].temperature = generate_random_temperature();
    }
}

// Function to print weather report for the week
void print_week_weather(const Weather week_weather[DAYS_IN_WEEK]) {
    printf("Weather report for the week:\n");
    printf("------------------------------------\n");
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("Day %d - Condition: %s, Temperature: %d°C\n", i + 1,
               week_weather[i].condition, week_weather[i].temperature);
    }
    printf("------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Weather week_weather[DAYS_IN_WEEK];

    // Simulate a week's weather
    simulate_week_weather(week_weather);
    
    // Print the weather report
    print_week_weather(week_weather);

    return 0;
}