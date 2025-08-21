//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define MAX_WEATHER_TYPES 5

// Weather types
const char *weather_types[MAX_WEATHER_TYPES] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Stormy",
    "Snowy"
};

// Structure to store weather data for a day
typedef struct {
    int day;
    const char *weather;
    int temperature; // in Celsius
} Weather;

// Function to generate random weather
const char *generate_random_weather() {
    int index = rand() % MAX_WEATHER_TYPES;
    return weather_types[index];
}

// Function to generate random temperature
int generate_random_temperature(const char *weather) {
    if (weather == weather_types[0]) { // Sunny
        return (rand() % 15) + 20; // 20-34 °C
    } else if (weather == weather_types[1]) { // Rainy
        return (rand() % 10) + 15; // 15-24 °C
    } else if (weather == weather_types[2]) { // Cloudy
        return (rand() % 10) + 12; // 12-21 °C
    } else if (weather == weather_types[3]) { // Stormy
        return (rand() % 20) - 5;  // -5 to 15 °C
    } else { // Snowy
        return (rand() % 5) - 10; // -10 to -5 °C
    }
}

// Function to create a week's worth of weather data
void generate_weekly_weather(Weather week[DAYS_IN_WEEK]) {
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        week[i].day = i + 1; // Days are 1 to 7
        week[i].weather = generate_random_weather();
        week[i].temperature = generate_random_temperature(week[i].weather);
    }
}

// Function to display weather data for the week
void display_weekly_weather(Weather week[DAYS_IN_WEEK]) {
    printf("Weather forecast for the week:\n");
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("Day %d: %s, Temperature: %d°C\n", 
            week[i].day, week[i].weather, week[i].temperature);
    }
}

// Function to query weather for a specific day
void query_weather(Weather week[DAYS_IN_WEEK], int day) {
    if (day < 1 || day > DAYS_IN_WEEK) {
        printf("Invalid day. Please enter a day between 1 and %d.\n", DAYS_IN_WEEK);
        return;
    }
    int index = day - 1;
    printf("Weather on Day %d: %s, Temperature: %d°C\n",
        week[index].day, week[index].weather, week[index].temperature);
}

int main() {
    Weather week[DAYS_IN_WEEK];
    srand(time(NULL)); // Seed for randomness

    generate_weekly_weather(week);
    display_weekly_weather(week);
    
    int day;
    while (1) {
        printf("Enter a day (1-7) to query the weather, or 0 to exit: ");
        scanf("%d", &day);
        if (day == 0) {
            break; // Exit the loop
        }
        query_weather(week, day);
    }

    printf("Thank you for using the Weather Simulation!\n");
    return 0;
}