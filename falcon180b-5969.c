//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CITIES 5
#define NUM_DAYS 7
#define CITY_WIDTH 80
#define CITY_HEIGHT 20

struct City {
    char name[20];
    int x, y;
    int temp;
    int humidity;
    int wind_speed;
};

void init_cities(struct City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temp = rand() % 50 + 10;
        cities[i].humidity = rand() % 101;
        cities[i].wind_speed = rand() % 11;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void print_city(struct City city) {
    printf("Name: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temp);
    printf("Humidity: %d%%\n", city.humidity);
    printf("Wind Speed: %d m/s\n\n", city.wind_speed);
}

void simulate_day(struct City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        int temp_change = rand() % 6 - 3;
        cities[i].temp += temp_change;
        if (cities[i].temp < 0) {
            cities[i].temp = 0;
        } else if (cities[i].temp > 50) {
            cities[i].temp = 50;
        }

        int humidity_change = rand() % 6 - 3;
        cities[i].humidity += humidity_change;
        if (cities[i].humidity < 0) {
            cities[i].humidity = 0;
        } else if (cities[i].humidity > 100) {
            cities[i].humidity = 100;
        }

        int wind_speed_change = rand() % 6 - 3;
        cities[i].wind_speed += wind_speed_change;
        if (cities[i].wind_speed < 0) {
            cities[i].wind_speed = 0;
        } else if (cities[i].wind_speed > 20) {
            cities[i].wind_speed = 20;
        }
    }
}

void print_cities(struct City cities[NUM_CITIES]) {
    printf("Day 1:\n");
    for (int i = 0; i < NUM_CITIES; i++) {
        print_city(cities[i]);
    }

    for (int day = 2; day <= NUM_DAYS; day++) {
        simulate_day(cities);
        printf("\nDay %d:\n", day);
        for (int i = 0; i < NUM_CITIES; i++) {
            print_city(cities[i]);
        }
    }
}

int main() {
    srand(time(NULL));

    struct City cities[NUM_CITIES];
    init_cities(cities);

    print_cities(cities);

    return 0;
}