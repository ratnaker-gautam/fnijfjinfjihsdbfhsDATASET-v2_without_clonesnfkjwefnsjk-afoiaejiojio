//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_DAYS 10
#define MAX_TEMP 100
#define MIN_TEMP 0

struct city {
    char name[50];
    int temperature;
};

void generate_random_weather(struct city *cities, int num_cities, int min_temp, int max_temp) {
    srand(time(NULL));
    for (int i = 0; i < num_cities; i++) {
        cities[i].temperature = rand() % (max_temp - min_temp + 1) + min_temp;
    }
}

void print_weather(struct city *cities, int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        printf("%s: %d\n", cities[i].name, cities[i].temperature);
    }
}

int main() {
    struct city cities[NUM_CITIES];
    char city_names[NUM_CITIES][50];

    // Initialize city names
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(city_names[i], "City %d", i + 1);
        strcpy(cities[i].name, city_names[i]);
    }

    // Generate random weather for the first day
    generate_random_weather(cities, NUM_CITIES, MIN_TEMP, MAX_TEMP);
    printf("Day 1:\n");
    print_weather(cities, NUM_CITIES);

    // Simulate weather changes over the next 9 days
    for (int i = 1; i <= NUM_DAYS - 1; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            if (cities[j].temperature >= MAX_TEMP) {
                cities[j].temperature--;
            } else if (cities[j].temperature <= MIN_TEMP) {
                cities[j].temperature++;
            } else {
                cities[j].temperature += rand() % 3 - 1;
            }
        }
        printf("\nDay %d:\n", i + 1);
        print_weather(cities, NUM_CITIES);
    }

    return 0;
}