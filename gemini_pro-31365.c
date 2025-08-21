//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    RAINY,
    STORMY,
    FOGGY,
    SANDSTORM
} weather_condition;

// Define the post-apocalyptic world
typedef struct {
    int day;
    int year;
    weather_condition weather;
    int temperature;
    int radiation;
} world;

// Initialize the world
world world_init() {
    world w;
    w.day = 1;
    w.year = 2077;
    w.weather = SUNNY;
    w.temperature = 20;
    w.radiation = 1;
    return w;
}

// Update the world
void world_update(world *w) {
    // Update the day and year
    w->day++;
    if (w->day == 366) {
        w->day = 1;
        w->year++;
    }

    // Update the weather
    int r = rand() % 100;
    if (r < 25) {
        w->weather = RAINY;
    } else if (r < 50) {
        w->weather = STORMY;
    } else if (r < 75) {
        w->weather = FOGGY;
    } else {
        w->weather = SANDSTORM;
    }

    // Update the temperature
    r = rand() % 20;
    if (r < 5) {
        w->temperature--;
    } else if (r < 10) {
        w->temperature++;
    }

    // Update the radiation
    r = rand() % 10;
    if (r < 5) {
        w->radiation++;
    } else if (r < 10) {
        w->radiation--;
    }
}

// Print the world
void world_print(world w) {
    printf("Day %d, Year %d\n", w.day, w.year);
    printf("Weather: %s\n", w.weather);
    printf("Temperature: %d\n", w.temperature);
    printf("Radiation: %d\n", w.radiation);
}

// Main function
int main() {
    // Initialize the world
    world w = world_init();

    // Update the world 100 times
    for (int i = 0; i < 100; i++) {
        world_update(&w);
    }

    // Print the world
    world_print(w);

    return 0;
}