//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} Weather;

City cities[MAX_CITIES];
Weather weather[MAX_DAYS];

void generateCities() {
    int i;

    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void generateWeather() {
    int i;

    for (i = 0; i < MAX_DAYS; i++) {
        weather[i].temperature = rand() % 41 - 20;
        weather[i].humidity = rand() % 101;
        weather[i].windSpeed = rand() % 21;
    }
}

void printCity(City city) {
    printf("%.2f,%.2f - %s\n", city.x, city.y, city.name);
}

void printWeather(Weather weather) {
    printf("%.2f°C, %.2f%% humidity, %.2f m/s wind\n", weather.temperature, weather.humidity, weather.windSpeed);
}

int main() {
    srand(time(NULL));

    generateCities();
    generateWeather();

    int choice;
    while (1) {
        printf("1. Print cities\n2. Print weather\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Cities:\n");
                for (int i = 0; i < MAX_CITIES; i++) {
                    printCity(cities[i]);
                }
                break;
            case 2:
                printf("Weather:\n");
                for (int i = 0; i < MAX_DAYS; i++) {
                    printWeather(weather[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}