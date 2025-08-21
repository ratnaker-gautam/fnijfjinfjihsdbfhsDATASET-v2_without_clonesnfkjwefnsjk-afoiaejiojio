//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_COUNT 4
#define WEATHER_TYPES 5

struct city {
    char name[20];
    int temperature;
    char weather[20];
};

void generate_weather(struct city *cities) {
    for (int i = 0; i < CITY_COUNT; i++) {
        cities[i].temperature = rand() % 30 + 1;
        switch (rand() % WEATHER_TYPES) {
            case 0:
                strcpy(cities[i].weather, "Sunny");
                break;
            case 1:
                strcpy(cities[i].weather, "Cloudy");
                break;
            case 2:
                strcpy(cities[i].weather, "Rainy");
                break;
            case 3:
                strcpy(cities[i].weather, "Snowy");
                break;
            case 4:
                strcpy(cities[i].weather, "Thunderstorm");
                break;
        }
    }
}

void print_weather(struct city *cities) {
    for (int i = 0; i < CITY_COUNT; i++) {
        printf("%s: %d°C, %s\n", cities[i].name, cities[i].temperature, cities[i].weather);
    }
}

int main() {
    srand(time(NULL));

    struct city cities[CITY_COUNT];

    strcpy(cities[0].name, "New York");
    strcpy(cities[1].name, "Los Angeles");
    strcpy(cities[2].name, "Chicago");
    strcpy(cities[3].name, "Houston");

    generate_weather(cities);
    print_weather(cities);

    return 0;
}