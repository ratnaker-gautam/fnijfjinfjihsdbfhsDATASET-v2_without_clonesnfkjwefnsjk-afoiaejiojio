//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 5

const char* cities[MAX_CITIES] = {"Sunny City", "Rainy Town", "Windyville", "Foggy Heights", "Snowy Valley"};
const char* weather_types[] = {"Sunny", "Rainy", "Windy", "Foggy", "Snowy"};
const char* temp_conditions[] = {"Freezing", "Cold", "Mild", "Warm", "Hot"};

typedef struct {
    const char* city;
    const char* weather;
    const char* temp_condition;
    int temperature; // in degrees Celsius
} Weather;

void generateWeather(Weather* w) {
    int weather_index = rand() % 5;
    int temp_index = rand() % 5;

    w->city = cities[rand() % MAX_CITIES];
    w->weather = weather_types[weather_index];
    w->temp_condition = temp_conditions[temp_index];
    w->temperature = (temp_index * 10) + (rand() % 10); // Random temp between 0 and 30
}

void displayWeather(Weather w) {
    printf("--------------------------------------------------\n");
    printf("Weather report for %s:\n", w.city);
    printf("Weather: %s\n", w.weather);
    printf("Temperature: %d°C (%s)\n", w.temperature, w.temp_condition);
    printf("--------------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather current_weather;

    printf("Welcome to the Lively Weather Simulator!\n");
    printf("Let's check the weather in various cities...\n\n");

    for (int i = 0; i < 10; i++) { // Generate weather for 10 iterations
        generateWeather(&current_weather);
        displayWeather(current_weather);
        sleep(1); // Simulating time delay for each weather report
    }

    printf("Thank you for using the Lively Weather Simulator!\n");
    return 0;
}