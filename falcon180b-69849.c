//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

typedef struct {
    char name[50];
    int x;
    int y;
} City;

typedef struct {
    int temp;
    int humidity;
    int windSpeed;
} Weather;

void generateRandomCity(City* city) {
    city->x = rand() % 100;
    city->y = rand() % 100;
    sprintf(city->name, "City %d", rand() % 1000);
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    Weather weather[MAX_CITIES][MAX_DAYS];

    for (int i = 0; i < MAX_CITIES; i++) {
        generateRandomCity(&cities[i]);

        for (int j = 0; j < MAX_DAYS; j++) {
            weather[i][j].temp = rand() % 50 + 10;
            weather[i][j].humidity = rand() % 100;
            weather[i][j].windSpeed = rand() % 20 + 1;
        }
    }

    printf("City\tWeather\n");

    for (int i = 0; i < MAX_CITIES; i++) {
        printf("%s\t", cities[i].name);

        for (int j = 0; j < MAX_DAYS; j++) {
            printf("%d°C, %d%% humidity, %d km/h wind\n", weather[i][j].temp, weather[i][j].humidity, weather[i][j].windSpeed);
        }
    }

    return 0;
}