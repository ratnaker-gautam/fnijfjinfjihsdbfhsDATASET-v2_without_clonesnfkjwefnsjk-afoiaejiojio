//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_DAYS 7

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
} City;

void generate_cities(City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 31 + 1;
        cities[i].humidity = rand() % 101;
        cities[i].wind_speed = rand() % 11;
    }
}

void print_cities(City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("City %s:\n", cities[i].name);
        printf("\tTemperature: %d\n", cities[i].temperature);
        printf("\tHumidity: %d\n", cities[i].humidity);
        printf("\tWind Speed: %d\n\n", cities[i].wind_speed);
    }
}

void simulate_weather(City cities[NUM_CITIES], int days) {
    for (int i = 0; i < days; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 6 - 3;
            cities[j].humidity += rand() % 6 - 3;
            cities[j].wind_speed += rand() % 6 - 3;
        }
        printf("Day %d:\n", i + 1);
        print_cities(cities);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    City cities[NUM_CITIES];
    generate_cities(cities);
    simulate_weather(cities, NUM_DAYS);
    return 0;
}