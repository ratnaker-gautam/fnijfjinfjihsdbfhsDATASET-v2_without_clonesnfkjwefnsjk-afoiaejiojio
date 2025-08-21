//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define SIZE 100
#define MIN_TEMP -50.0
#define MAX_TEMP 50.0
#define MIN_PRES 950.0
#define MAX_PRES 1050.0
#define MIN_HUM 0.0
#define MAX_HUM 100.0
#define RANDOM_SEED 12345
struct Weather {
    double temperature;
    double pressure;
    double humidity;
};
void generate_random_number(double min, double max, double* random_number) {
    double range = max - min;
    double random_value = (double) rand() / RAND_MAX;
    *random_number = min + random_value * range;
}
void update_weather(struct Weather* weather) {
    double temperature_change = (drand48() * 2 - 1) * 5.0;
    double pressure_change = (drand48() * 2 - 1) * 50.0;
    double humidity_change = (drand48() * 2 - 1) * 10.0;
    weather->temperature += temperature_change;
    if (weather->temperature < MIN_TEMP) {
        weather->temperature = MIN_TEMP;
    } else if (weather->temperature > MAX_TEMP) {
        weather->temperature = MAX_TEMP;
    }
    weather->pressure += pressure_change;
    if (weather->pressure < MIN_PRES) {
        weather->pressure = MIN_PRES;
    } else if (weather->pressure > MAX_PRES) {
        weather->pressure = MAX_PRES;
    }
    weather->humidity += humidity_change;
    if (weather->humidity < MIN_HUM) {
        weather->humidity = MIN_HUM;
    } else if (weather->humidity > MAX_HUM) {
        weather->humidity = MAX_HUM;
    }
}
int main() {
    srand(RANDOM_SEED);
    struct Weather weather[SIZE];
    for (int i = 0; i < SIZE; i++) {
        weather[i].temperature = MIN_TEMP;
        weather[i].pressure = MIN_PRES;
        weather[i].humidity = MIN_HUM;
    }
    clock_t start = clock();
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < SIZE; j++) {
            update_weather(&weather[j]);
        }
    }
    clock_t end = clock();
    double time_taken = (end - start) / CLOCKS_PER_SEC;
    printf("Simulation complete. Time taken: %.2f seconds.\n", time_taken);
    for (int i = 0; i < SIZE; i++) {
        printf("Weather at index %d: Temperature: %.2f, Pressure: %.2f, Humidity: %.2f\n", i, weather[i].temperature, weather[i].pressure, weather[i].humidity);
    }
    return 0;
}