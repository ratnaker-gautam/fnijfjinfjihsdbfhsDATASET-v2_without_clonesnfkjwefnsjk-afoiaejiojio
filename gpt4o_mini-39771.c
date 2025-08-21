//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

typedef struct {
    int temperature; // in degrees Celsius
    char description[30]; // weather type
    float wind_speed; // in km/h
} Weather;

const char *weather_conditions[] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Windy",
    "Foggy",
    "Snowy",
    "Partly Cloudy"
};

void generate_weather(Weather *week_weather) {
    srand(time(NULL));

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        week_weather[i].temperature = (rand() % 31) - 10; // Random temperature from -10 to 20
        int condition_index = rand() % 7;
        snprintf(week_weather[i].description, sizeof(week_weather[i].description), "%s", weather_conditions[condition_index]);
        week_weather[i].wind_speed = (rand() % 21 + 5) / 2.0; // Random wind speed from 2.5 to 10.0 km/h
    }
}

void display_weather(const Weather *week_weather) {
    printf("Weekly Weather Forecast:\n");
    printf("------------------------\n");
    printf("%-10s %-10s %-20s %-15s\n", "Day", "Temp(C)", "Condition", "Wind Speed (km/h)");
    printf("------------------------\n");

    const char *days_of_week[] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("%-10s %-10d %-20s %-15.1f\n", days_of_week[i], week_weather[i].temperature,
               week_weather[i].description, week_weather[i].wind_speed);
    }
    
    printf("------------------------\n");
}

int main() {
    Weather week_weather[DAYS_IN_WEEK];

    generate_weather(week_weather);
    display_weather(week_weather);

    printf("May your week be filled with beautiful weather and serene moments! 🌤️🌳\n");
    
    return 0;
}