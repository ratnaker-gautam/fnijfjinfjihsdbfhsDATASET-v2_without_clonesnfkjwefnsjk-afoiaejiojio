//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define global variables
#define MAX_CITIES 10
#define MAX_DAYS 30
#define MIN_TEMP -10
#define MAX_TEMP 40

struct city {
    char name[20];
    int population;
    int latitude;
    int longitude;
    float average_temp;
};

void init_city(struct city* city) {
    city->population = rand() % 1000000;
    city->latitude = rand() % 90 - 45;
    city->longitude = rand() % 180 - 90;
    city->average_temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
    sprintf(city->name, "City %d", rand() % 1000000);
}

void print_city(struct city* city) {
    printf("City name: %s\n", city->name);
    printf("Population: %d\n", city->population);
    printf("Latitude: %d\n", city->latitude);
    printf("Longitude: %d\n", city->longitude);
    printf("Average temperature: %.2f\n", city->average_temp);
}

int main() {
    srand(time(NULL));

    // Initialize cities
    struct city cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        init_city(&cities[i]);
    }

    // Simulate weather for 30 days
    for (int day = 0; day < MAX_DAYS; day++) {
        for (int i = 0; i < MAX_CITIES; i++) {
            cities[i].average_temp += rand() % 5 - 2;
        }
        printf("\nDay %d\n", day + 1);
        for (int i = 0; i < MAX_CITIES; i++) {
            print_city(&cities[i]);
        }
    }

    return 0;
}