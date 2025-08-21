//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 365

struct City {
    char name[20];
    int temperature;
    int humidity;
};

void generate_random_weather(struct City* city) {
    city->temperature = rand() % 40 + 10;
    city->humidity = rand() % 70;
}

int main() {
    struct City cities[NUM_CITIES];
    int i;

    // Initialize city names
    for (i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Generate random weather for the first day
    srand(time(NULL));
    for (i = 0; i < NUM_CITIES; i++) {
        generate_random_weather(&cities[i]);
    }

    printf("Initial weather conditions:\n");
    for (i = 0; i < NUM_CITIES; i++) {
        printf("%s: Temperature %d°C, Humidity %d%%\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }

    // Simulate weather changes for the next 364 days
    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("\nDay %d:\n", day);
        for (i = 0; i < NUM_CITIES; i++) {
            int temp_change = rand() % 6 - 3;
            int humidity_change = rand() % 11 - 5;

            cities[i].temperature += temp_change;
            if (cities[i].temperature < 0) {
                cities[i].temperature = 0;
            } else if (cities[i].temperature > 50) {
                cities[i].temperature = 50;
            }

            cities[i].humidity += humidity_change;
            if (cities[i].humidity < 0) {
                cities[i].humidity = 0;
            } else if (cities[i].humidity > 100) {
                cities[i].humidity = 100;
            }

            printf("%s: Temperature %d°C, Humidity %d%%\n", cities[i].name, cities[i].temperature, cities[i].humidity);
        }
    }

    return 0;
}