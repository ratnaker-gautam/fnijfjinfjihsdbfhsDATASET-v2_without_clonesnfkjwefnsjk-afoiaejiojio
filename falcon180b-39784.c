//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50

typedef struct {
    char name[20];
    int x, y;
    int temp[MAX_DAYS];
} City;

void init_cities(City cities[], int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        for (int j = 0; j < MAX_DAYS; j++) {
            cities[i].temp[j] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        }
    }
}

void print_city(City city) {
    printf("City: %s\n", city.name);
    printf("Location: (%d, %d)\n", city.x, city.y);
    printf("Temperatures:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d: %d\n", i + 1, city.temp[i]);
    }
}

void simulate_weather(City cities[], int num_cities, int num_days) {
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_days; j++) {
            int temp_change = rand() % 10 - 5;
            cities[i].temp[j] += temp_change;
            if (cities[i].temp[j] < MIN_TEMP) {
                cities[i].temp[j] = MIN_TEMP;
            } else if (cities[i].temp[j] > MAX_TEMP) {
                cities[i].temp[j] = MAX_TEMP;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    City cities[MAX_CITIES];
    int num_cities = rand() % MAX_CITIES + 1;
    init_cities(cities, num_cities);
    int num_days = rand() % MAX_DAYS + 1;
    simulate_weather(cities, num_cities, num_days);
    for (int i = 0; i < num_cities; i++) {
        print_city(cities[i]);
    }
    return 0;
}