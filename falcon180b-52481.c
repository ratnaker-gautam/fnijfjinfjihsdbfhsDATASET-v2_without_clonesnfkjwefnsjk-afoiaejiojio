//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY_NUM 10
#define MAX_DAY_NUM 365
#define MAX_HOUR_NUM 24

typedef struct {
    char name[64];
    double latitude;
    double longitude;
    double temperature;
    double humidity;
    double pressure;
} City;

void init_city(City *city) {
    strcpy(city->name, "");
    city->latitude = 0;
    city->longitude = 0;
    city->temperature = 0;
    city->humidity = 0;
    city->pressure = 0;
}

void init_cities(City cities[MAX_CITY_NUM]) {
    for (int i = 0; i < MAX_CITY_NUM; i++) {
        init_city(&cities[i]);
    }
}

void init_weather(City *city) {
    city->temperature = rand() % 30 + 1;
    city->humidity = rand() % 100;
    city->pressure = rand() % 1013 + 1;
}

void print_city(City city) {
    printf("City: %s\n", city.name);
    printf("Latitude: %.2lf\n", city.latitude);
    printf("Longitude: %.2lf\n", city.longitude);
    printf("Temperature: %.2lf\n", city.temperature);
    printf("Humidity: %.2lf%%\n", city.humidity);
    printf("Pressure: %.2lf hPa\n", city.pressure);
    printf("\n");
}

void print_cities(City cities[MAX_CITY_NUM]) {
    for (int i = 0; i < MAX_CITY_NUM; i++) {
        print_city(cities[i]);
    }
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITY_NUM];
    init_cities(cities);

    int city_num = 0;
    while (city_num < MAX_CITY_NUM) {
        printf("Enter city name: ");
        scanf("%s", cities[city_num].name);
        printf("Enter city latitude: ");
        scanf("%lf", &cities[city_num].latitude);
        printf("Enter city longitude: ");
        scanf("%lf", &cities[city_num].longitude);
        city_num++;
    }

    int day_num = 0;
    while (day_num < MAX_DAY_NUM) {
        for (int i = 0; i < city_num; i++) {
            init_weather(&cities[i]);
        }
        print_cities(cities);
        day_num++;
    }

    return 0;
}