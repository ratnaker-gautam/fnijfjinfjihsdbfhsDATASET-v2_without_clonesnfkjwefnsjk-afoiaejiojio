//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DATA 365

struct city {
    char name[20];
    int x, y;
    int temperature[MAX_DATA];
    int humidity[MAX_DATA];
};

struct city cities[MAX_CITIES];
int num_cities;

void init_cities() {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        cities[i].temperature[0] = rand() % 30 + 1;
        cities[i].humidity[0] = rand() % 100;
    }
}

void print_city(struct city *city) {
    printf("City: %s\n", city->name);
    printf("Location: (%d, %d)\n", city->x, city->y);
    printf("Temperature: %d degrees Celsius\n", city->temperature[0]);
    printf("Humidity: %d%%\n\n", city->humidity[0]);
}

void simulate_day(int day) {
    int i;
    for (i = 0; i < num_cities; i++) {
        int temp = cities[i].temperature[day];
        int humidity = cities[i].humidity[day];

        if (temp > 25 && humidity > 60) {
            cities[i].temperature[day] = temp - 1;
            cities[i].humidity[day] = humidity - 5;
        } else if (temp < 20 && humidity < 40) {
            cities[i].temperature[day] = temp + 1;
            cities[i].humidity[day] = humidity + 5;
        } else {
            cities[i].temperature[day] = temp;
            cities[i].humidity[day] = humidity;
        }
    }
}

int main() {
    srand(time(NULL));
    init_cities();

    int day = 0;
    while (day < MAX_DATA) {
        system("clear");
        printf("Weather Simulation - Day %d\n\n", day + 1);

        int i;
        for (i = 0; i < num_cities; i++) {
            print_city(&cities[i]);
        }

        simulate_day(day);
        day++;

        sleep(1);
    }

    return 0;
}