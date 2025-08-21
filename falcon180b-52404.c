//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 5

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int precipitation;
    int windSpeed;
    int weatherType;
} Weather;

typedef struct {
    int numCities;
    Weather cities[MAX_CITIES];
} World;

void initWorld(World* world) {
    world->numCities = 0;
}

void addCity(World* world, const char* name) {
    if (world->numCities >= MAX_CITIES) {
        printf("Error: Too many cities.\n");
        return;
    }

    Weather city = {
       .name = name,
       .temperature = rand() % 100,
       .humidity = rand() % 100,
       .precipitation = rand() % 100,
       .windSpeed = rand() % 100,
       .weatherType = rand() % MAX_WEATHER_TYPES
    };

    world->cities[world->numCities++] = city;
}

void printCity(const Weather* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n", city->humidity);
    printf("Precipitation: %d\n", city->precipitation);
    printf("Wind Speed: %d\n", city->windSpeed);
    printf("Weather Type: %d\n\n", city->weatherType);
}

void printWorld(const World* world) {
    for (int i = 0; i < world->numCities; i++) {
        printCity(&world->cities[i]);
    }
}

int main() {
    srand(time(NULL));

    World world;
    initWorld(&world);

    addCity(&world, "New York");
    addCity(&world, "Los Angeles");
    addCity(&world, "Chicago");
    addCity(&world, "Houston");
    addCity(&world, "Philadelphia");

    printWorld(&world);

    return 0;
}