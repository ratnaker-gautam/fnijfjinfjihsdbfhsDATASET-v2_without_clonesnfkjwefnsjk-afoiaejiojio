//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_CITIES 20

// Structure for passing data between threads
typedef struct {
    int id;
    int temperature;
    int humidity;
    int wind_speed;
} City;

// Function prototypes
void *update_weather(void *arg);
void display_weather(City cities[], int num_cities);

int main() {
    pthread_t threads[MAX_THREADS];
    City cities[MAX_CITIES];
    int num_cities = 0;
    int i, j;

    // Initialize random seed
    srand(time(NULL));

    // Create cities
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].id = i + 1;
        cities[i].temperature = rand() % 41 + 10;
        cities[i].humidity = rand() % 101;
        cities[i].wind_speed = rand() % 21 + 5;
        num_cities++;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS && i < num_cities; i++) {
        pthread_create(&threads[i], NULL, update_weather, (void *)&cities[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final weather conditions
    printf("Weather conditions after 1 hour:\n");
    display_weather(cities, num_cities);

    return 0;
}

// Update weather conditions for each city
void *update_weather(void *arg) {
    City *city = (City *)arg;
    int temperature_change = rand() % 6 - 3;
    int humidity_change = rand() % 6 - 3;
    int wind_speed_change = rand() % 6 - 3;

    city->temperature += temperature_change;
    if (city->temperature < 0) {
        city->temperature = 0;
    } else if (city->temperature > 50) {
        city->temperature = 50;
    }

    city->humidity += humidity_change;
    if (city->humidity < 0) {
        city->humidity = 0;
    } else if (city->humidity > 100) {
        city->humidity = 100;
    }

    city->wind_speed += wind_speed_change;
    if (city->wind_speed < 0) {
        city->wind_speed = 0;
    } else if (city->wind_speed > 50) {
        city->wind_speed = 50;
    }
}

// Display weather conditions for each city
void display_weather(City cities[], int num_cities) {
    int i;

    printf("ID\tTemperature\tHumidity\tWind Speed\n");
    for (i = 0; i < num_cities; i++) {
        printf("%d\t%d\t\t%d\t\t%d\n", cities[i].id, cities[i].temperature, cities[i].humidity, cities[i].wind_speed);
    }
}