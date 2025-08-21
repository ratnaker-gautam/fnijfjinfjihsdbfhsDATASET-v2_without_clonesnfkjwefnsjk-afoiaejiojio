//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define SIZE 10
#define PI M_PI

typedef struct {
    double latitude;
    double longitude;
    double temperature;
    double humidity;
} WeatherData;

WeatherData cities[SIZE] = {
    {37.7749, -122.4194, 25.0, 60.0}, // San Francisco
    {40.7128, -74.0060, 20.0, 80.0}, // New York City
    {51.5074, 0.0762, 15.0, 90.0}, // London
    {45.5231, 122.6765, 5.0, 45.0}, // Tokyo
    {35.6895, 139.6917, -10.0, 30.0}, // Sydney
    {-33.8650, 151.2093, 15.0, 50.0}, // Melbourne
    {-23.5505, -46.6333, 10.0, 70.0}, // Sao Paulo
    {-27.2168, -55.9477, 5.0, 85.0}, // Buenos Aires
    {59.9324, 30.3351, -10.0, 55.0}, // Moscow
    {55.7558, 37.6176, 5.0, 70.0} // Istanbul
};

void update_weather(WeatherData* city) {
    double rand_temp = (double) rand() / RAND_MAX * 50.0 - 25.0;
    double rand_humidity = (double) rand() / RAND_MAX * 100.0;

    city->temperature += 0.1 * (40.0 - city->temperature);
    city->temperature += rand_temp;

    city->humidity += 0.1 * (70.0 - city->humidity);
    city->humidity += rand_humidity / 100.0;
}

int main() {
    srand(time(NULL));

    clock_t start = clock();

    for (int i = 0; i < SIZE; i++) {
        update_weather(&cities[i]);
        printf("City %d:\n", i + 1);
        printf("Latitude: %.6f\n", cities[i].latitude);
        printf("Longitude: %.6f\n", cities[i].longitude);
        printf("Temperature: %.1f°C\n", cities[i].temperature);
        printf("Humidity: %.1f%%\n", cities[i].humidity);
        printf("\n");
    }

    clock_t end = clock();
    double elapsed_time = (double) (end - start) / CLOCKS_PER_SEC;

    printf("Simulation completed in %.2f seconds.\n", elapsed_time);

    return 0;
}