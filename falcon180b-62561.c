//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY 100
#define MAX_DAY 365

struct city {
    char name[20];
    int temperature;
    int humidity;
};

struct day {
    int day_number;
    int temperature[MAX_CITY];
    int humidity[MAX_CITY];
};

void init_city(struct city *city) {
    strcpy(city->name, "Unknown");
    city->temperature = 0;
    city->humidity = 0;
}

void init_day(struct day *day) {
    day->day_number = 1;
    for (int i = 0; i < MAX_CITY; i++) {
        day->temperature[i] = 0;
        day->humidity[i] = 0;
    }
}

void print_city(struct city city) {
    printf("City name: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
}

void print_day(struct day day) {
    printf("Day %d:\n", day.day_number);
    for (int i = 0; i < MAX_CITY; i++) {
        printf("City %d: %d %d\n", i + 1, day.temperature[i], day.humidity[i]);
    }
}

int get_weather_data(struct city *city) {
    int temperature = rand() % 31 - 15;
    int humidity = rand() % 101;

    city->temperature = temperature;
    city->humidity = humidity;

    return 0;
}

int main() {
    srand(time(NULL));

    struct city cities[MAX_CITY];
    for (int i = 0; i < MAX_CITY; i++) {
        init_city(&cities[i]);
    }

    struct day days[MAX_DAY];
    for (int i = 0; i < MAX_DAY; i++) {
        init_day(&days[i]);
    }

    for (int i = 0; i < MAX_DAY; i++) {
        for (int j = 0; j < MAX_CITY; j++) {
            get_weather_data(&cities[j]);
            days[i].temperature[j] = cities[j].temperature;
            days[i].humidity[j] = cities[j].humidity;
        }
        print_day(days[i]);
    }

    return 0;
}