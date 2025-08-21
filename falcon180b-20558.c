//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 30

struct City {
    char name[20];
    int temperature;
    int humidity;
};

void generate_cities(struct City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 100;
        cities[i].humidity = rand() % 100;
    }
}

void print_cities(struct City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("%s: Temperature %d°C, Humidity %d%%\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
}

void simulate_weather(struct City cities[], int days) {
    srand(time(NULL));

    for (int i = 0; i < days; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 10 - 5;
            cities[j].humidity += rand() % 10 - 5;
        }

        printf("Day %d:\n", i + 1);
        print_cities(cities);
    }
}

int main() {
    struct City cities[NUM_CITIES];
    generate_cities(cities);

    printf("Initial weather conditions:\n");
    print_cities(cities);

    simulate_weather(cities, NUM_DAYS);

    return 0;
}