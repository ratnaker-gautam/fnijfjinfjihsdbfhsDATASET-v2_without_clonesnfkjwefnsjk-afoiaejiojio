//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CITIES 10
#define WEATHER_TYPES 5

// Function prototypes
void generate_weather(int city_id);
int get_weather_type();
void print_weather(int city_id);

int main() {
    srand(time(NULL));
    int cities[MAX_CITIES] = {0};
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i] = rand() % 100;
    }

    while (1) {
        for (int i = 0; i < MAX_CITIES; i++) {
            generate_weather(cities[i]);
        }
        printf("\n");
        for (int i = 0; i < MAX_CITIES; i++) {
            print_weather(cities[i]);
        }
        printf("\n");
        sleep(1);
    }

    return 0;
}

void generate_weather(int city_id) {
    int weather_type = get_weather_type();
    switch (weather_type) {
        case 0:
            printf("City %d: It's sunny today!\n", city_id);
            break;
        case 1:
            printf("City %d: It's cloudy today.\n", city_id);
            break;
        case 2:
            printf("City %d: It's raining today.\n", city_id);
            break;
        case 3:
            printf("City %d: It's snowing today.\n", city_id);
            break;
        case 4:
            printf("City %d: There's a thunderstorm today.\n", city_id);
            break;
    }
}

int get_weather_type() {
    int weather_type = rand() % WEATHER_TYPES;
    return weather_type;
}

void print_weather(int city_id) {
    printf("City %d: ", city_id);
    if (rand() % 2) {
        printf("It's warm today.\n");
    } else {
        printf("It's cold today.\n");
    }
}