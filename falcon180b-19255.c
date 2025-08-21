//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 5
#define MAX_WEATHER_EVENTS 3

typedef struct {
    char name[20];
    int x;
    int y;
    int weather_type;
    int weather_event;
} City;

void generate_cities(City* cities) {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].name[0] = 'A' + i;
        cities[i].x = rand() % 50 + 1;
        cities[i].y = rand() % 50 + 1;
        cities[i].weather_type = rand() % MAX_WEATHER_TYPES;
        cities[i].weather_event = rand() % MAX_WEATHER_EVENTS;
    }
}

void display_weather(City* cities) {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City %c: ", cities[i].name[0]);
        switch (cities[i].weather_type) {
            case 0:
                printf("Sunny\n");
                break;
            case 1:
                printf("Cloudy\n");
                break;
            case 2:
                printf("Rainy\n");
                break;
            case 3:
                printf("Stormy\n");
                break;
            case 4:
                printf("Snowy\n");
                break;
        }
    }
}

int main() {
    City cities[MAX_CITIES];
    generate_cities(cities);
    display_weather(cities);
    return 0;
}