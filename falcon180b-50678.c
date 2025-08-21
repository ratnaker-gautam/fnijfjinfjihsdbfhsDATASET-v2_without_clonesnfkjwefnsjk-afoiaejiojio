//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// constants
#define MAX_CITIES 100
#define MIN_TEMP -50
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// structures
typedef struct {
    char name[20];
    double temperature;
    double humidity;
} City;

// functions
void generate_random_city(City *city) {
    city->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    city->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    sprintf(city->name, "City %d", rand() % MAX_CITIES);
}

void print_city(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %.2f\n", city->temperature);
    printf("Humidity: %.2f\n\n", city->humidity);
}

int main() {
    srand(time(NULL));
    City cities[MAX_CITIES];

    // generate random cities
    for (int i = 0; i < MAX_CITIES; i++) {
        generate_random_city(&cities[i]);
    }

    // print initial weather conditions
    printf("Initial weather conditions:\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        print_city(&cities[i]);
    }

    // simulate weather changes
    for (int i = 0; i < 24; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            if (i % 3 == 0) { // every 3 hours
                cities[j].temperature += rand() % 3 - 1; // random temperature change between -1 and 1 degree
            }
            if (i % 6 == 0) { // every 6 hours
                cities[j].humidity += rand() % 6 - 3; // random humidity change between -3 and 3 percent
            }
        }
        printf("\nWeather conditions after %d hours:\n", i + 1);
        for (int j = 0; j < MAX_CITIES; j++) {
            print_city(&cities[j]);
        }
        printf("\n");
    }

    return 0;
}