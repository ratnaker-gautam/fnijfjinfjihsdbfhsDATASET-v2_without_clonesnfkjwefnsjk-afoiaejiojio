//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

City cities[MAX_CITIES];
int num_cities;

void read_cities(void) {
    FILE *fp;
    char line[80];
    int i = 0;

    fp = fopen("cities.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open cities.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_CITIES) {
            printf("Error: Too many cities in cities.txt\n");
            exit(1);
        }
        strcpy(cities[i].name, line);
        i++;
    }

    num_cities = i;
    fclose(fp);
}

void init_cities(void) {
    int i;

    for (i = 0; i < num_cities; i++) {
        cities[i].temperature = rand() % 100;
        cities[i].humidity = rand() % 100;
    }
}

void print_cities(void) {
    int i;

    for (i = 0; i < num_cities; i++) {
        printf("%s: Temperature = %d, Humidity = %d\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
}

void simulate_weather(int days) {
    int i, j;
    int temp_change, hum_change;

    srand(time(NULL));

    for (i = 0; i < days; i++) {
        for (j = 0; j < num_cities; j++) {
            temp_change = rand() % 10 - 5;
            cities[j].temperature += temp_change;

            if (cities[j].temperature < 0) {
                cities[j].temperature = 0;
            }

            hum_change = rand() % 10 - 5;
            cities[j].humidity += hum_change;

            if (cities[j].humidity < 0) {
                cities[j].humidity = 0;
            }
        }
    }
}

int main(void) {
    read_cities();
    init_cities();
    simulate_weather(MAX_DAYS);
    print_cities();

    return 0;
}