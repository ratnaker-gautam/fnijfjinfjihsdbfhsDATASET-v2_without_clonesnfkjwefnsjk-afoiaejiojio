//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

// Structure to hold weather data
typedef struct {
    float temperature; // in Celsius
    float humidity;    // in percentage
    float wind_speed;  // in km/h
} Weather;

// Function to generate random float in a specified range
float random_float(float min, float max) {
    return min + (rand() / (RAND_MAX + 1.0)) * (max - min);
}

// Function to generate weather for one day
Weather generate_daily_weather() {
    Weather day;
    day.temperature = random_float(-10.0, 35.0); // Random temperature between -10 and 35
    day.humidity = random_float(0.0, 100.0);     // Random humidity between 0% and 100%
    day.wind_speed = random_float(0.0, 80.0);    // Random wind speed between 0 and 80 km/h
    return day;
}

// Function to print weather report for a week
void print_weekly_weather(Weather week[DAYS_IN_WEEK]) {
    printf("Weekly Weather Report:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (km/h)\n");
    printf("------------------------------------------------------\n");

    for(int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("%d\t%.2f\t\t\t%.2f\t\t%.2f\n", i + 1, 
               week[i].temperature, 
               week[i].humidity, 
               week[i].wind_speed);
    }
}

int main() {
    // Seed the random number generator
    srand(time(0));

    // Array to hold weather data for each day of the week
    Weather week[DAYS_IN_WEEK];

    // Generate weather for each day
    for(int i = 0; i < DAYS_IN_WEEK; i++) {
        week[i] = generate_daily_weather();
    }

    // Print the weekly weather report
    print_weekly_weather(week);

    return 0;
}