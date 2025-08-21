//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CITIES 10
#define MAX_DAYS 365

typedef struct {
    char name[20];
    double latitude;
    double longitude;
} City;

typedef struct {
    int day;
    double temperature;
    double humidity;
    double windSpeed;
} Weather;

void generateRandomCity(City *city) {
    city->latitude = rand() % 90 + -45;
    city->longitude = rand() % 180 + -90;
    sprintf(city->name, "City %d", rand() % MAX_CITIES);
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        generateRandomCity(&cities[i]);
    }

    Weather weather[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = rand() % 30 + 10;
        weather[i].humidity = rand() % 50 + 30;
        weather[i].windSpeed = rand() % 20 + 5;
    }

    printf("Weather Simulation\n");
    printf("===================\n");

    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City %s: ", cities[i].name);
        for (int j = 0; j < MAX_DAYS; j++) {
            printf("%d: %.2f°C, %.2f%% humidity, %.2f m/s wind\n", j + 1, weather[j].temperature, weather[j].humidity, weather[j].windSpeed);
        }
    }

    return 0;
}