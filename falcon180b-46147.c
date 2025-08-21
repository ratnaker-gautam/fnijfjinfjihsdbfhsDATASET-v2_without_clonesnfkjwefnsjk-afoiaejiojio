//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

typedef struct {
    char name[100];
    int temperature;
    int humidity;
    int pressure;
} City;

City cities[MAX_CITIES];

void generate_cities() {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature = rand() % 50 + 10;
        cities[i].humidity = rand() % 100;
        cities[i].pressure = rand() % 1013 + 850;
    }
}

void print_city(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temperature);
    printf("Humidity: %d%%\n", city.humidity);
    printf("Pressure: %d hPa\n\n", city.pressure);
}

void simulate_weather(int days) {
    int i, j;
    for (i = 0; i < days; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            cities[j].temperature += rand() % 10 - 5;
            if (cities[j].temperature < 0)
                cities[j].temperature = 0;
            cities[j].humidity += rand() % 10;
            if (cities[j].humidity > 100)
                cities[j].humidity = 100;
            cities[j].pressure += rand() % 10;
            if (cities[j].pressure < 850)
                cities[j].pressure = 850;
        }
        printf("Day %d:\n", i + 1);
        for (j = 0; j < MAX_CITIES; j++) {
            print_city(cities[j]);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_cities();
    simulate_weather(MAX_DAYS);
    return 0;
}