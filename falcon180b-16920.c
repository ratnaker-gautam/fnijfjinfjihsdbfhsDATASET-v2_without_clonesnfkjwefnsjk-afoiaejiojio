//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHER_TYPES 4
#define NUM_DAYS 30

enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

struct city {
    char name[50];
    int x_coord;
    int y_coord;
    int weather_type;
};

void generate_weather(struct city* cities, int num_cities, int num_days) {
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_days; j++) {
            int random_weather = rand() % NUM_WEATHER_TYPES;
            cities[i].weather_type = random_weather;
        }
    }
}

void print_weather(struct city* cities, int num_cities, int num_days) {
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_days; j++) {
            switch (cities[i].weather_type) {
                case SUNNY:
                    printf("Sunny in %s\n", cities[i].name);
                    break;
                case CLOUDY:
                    printf("Cloudy in %s\n", cities[i].name);
                    break;
                case RAINY:
                    printf("Rainy in %s\n", cities[i].name);
                    break;
                case STORMY:
                    printf("Stormy in %s\n", cities[i].name);
                    break;
            }
        }
    }
}

int main() {
    struct city cities[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].x_coord = rand() % 100;
        cities[i].y_coord = rand() % 100;
    }
    generate_weather(cities, NUM_CITIES, NUM_DAYS);
    print_weather(cities, NUM_CITIES, NUM_DAYS);
    return 0;
}