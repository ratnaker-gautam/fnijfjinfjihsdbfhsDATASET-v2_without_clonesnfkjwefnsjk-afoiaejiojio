//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMP 50
#define MIN_TEMP -50
#define MAX_RAIN 100
#define MIN_RAIN 0
#define MAX_WIND 50
#define MIN_WIND 0

typedef struct {
    char name[20];
    int temp;
    int rain;
    int wind;
} City;

City cities[MAX_CITIES];
int num_cities;

void init_cities() {
    num_cities = 0;
}

void add_city(char *name) {
    if (num_cities >= MAX_CITIES) {
        printf("Error: Too many cities.\n");
        exit(1);
    }
    strcpy(cities[num_cities].name, name);
    cities[num_cities].temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    cities[num_cities].rain = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;
    cities[num_cities].wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
    num_cities++;
}

void print_cities() {
    printf("City\tTemperature\tRainfall\tWind Speed\n");
    for (int i = 0; i < num_cities; i++) {
        printf("%s\t%d\t%d\t%d\n", cities[i].name, cities[i].temp, cities[i].rain, cities[i].wind);
    }
}

int main() {
    srand(time(NULL));
    init_cities();
    add_city("New York");
    add_city("Los Angeles");
    add_city("Chicago");
    add_city("Houston");
    print_cities();
    return 0;
}