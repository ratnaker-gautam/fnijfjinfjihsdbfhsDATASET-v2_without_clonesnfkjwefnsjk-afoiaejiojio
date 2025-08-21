//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DAYS 30
#define STORM_THRESHOLD 75
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

const char *weather_conditions[] = {
    "Sunny", 
    "Cloudy", 
    "Rainy", 
    "Stormy"
};

typedef struct {
    char day[12];
    int condition;
    int temperature;
} WeatherDay;

void generate_weather_data(WeatherDay *forecast) {
    for (int i = 0; i < DAYS; i++) {
        snprintf(forecast[i].day, sizeof(forecast[i].day), "Day %d", i + 1);
        forecast[i].temperature = rand() % 101; // Temperature between 0 and 100

        int storm_chance = rand() % 100; // Chance for storm
        if (storm_chance < STORM_THRESHOLD) {
            forecast[i].condition = STORMY; // Stormy condition
        } else if (forecast[i].temperature < 70) {
            forecast[i].condition = RAINY; // Rainy condition
        } else if (forecast[i].temperature >= 70 && forecast[i].temperature < 90) {
            forecast[i].condition = CLOUDY; // Cloudy condition
        } else {
            forecast[i].condition = SUNNY; // Sunny condition
        }
    }
}

void display_weather(const WeatherDay *forecast) {
    printf("Weather Forecast for the Month:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        printf("%s: %s, Temperature: %d°F\n", 
                forecast[i].day, 
                weather_conditions[forecast[i].condition], 
                forecast[i].temperature);
    }
    printf("-------------------------------------------------\n");
}

void simulate_weather() {
    srand(time(NULL)); // Seed random number generator
    WeatherDay forecast[DAYS];

    generate_weather_data(forecast);
    display_weather(forecast);
}

void get_user_input() {
    char input[10];
    printf("Do you want to see the weather forecast? (yes/no): ");
    fgets(input, sizeof(input), stdin);
    
    if (strncmp(input, "yes", 3) == 0 || strncmp(input, "Yes", 3) == 0) {
        simulate_weather();
    } else {
        printf("Okay! Have a great day!\n");
    }
}

int main() {
    printf("=== Dreaming of Weather ===\n\n");
    get_user_input();
    return 0;
}