//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DISTANCE 1000000000
#define EARTH_RADIUS 6371
#define EARTH_CIRCUMFERENCE 40075
#define NUM_CITIES 1000
#define INVASION_THRESHOLD 0.1
#define INVASION_PROBABILITY 0.01

typedef struct {
    double latitude;
    double longitude;
} City;

void generateRandomCity(City* city) {
    city->latitude = rand() % 180 - 90;
    city->longitude = rand() % 360;
}

double distanceBetweenCities(City city1, City city2) {
    double dLat = city2.latitude - city1.latitude;
    double dLon = city2.longitude - city1.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(city1.latitude) * cos(city2.latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        generateRandomCity(&cities[i]);
    }

    int numInvasions = 0;

    for (int i = 0; i < NUM_CITIES - 1; i++) {
        for (int j = i + 1; j < NUM_CITIES; j++) {
            double distance = distanceBetweenCities(cities[i], cities[j]);

            if (distance <= MAX_DISTANCE) {
                double invasionProbability = INVASION_PROBABILITY;
                if (distance > EARTH_RADIUS) {
                    invasionProbability *= pow(distance / EARTH_RADIUS, 2);
                }

                if (rand() % 100 <= invasionProbability * INVASION_THRESHOLD) {
                    numInvasions++;
                }
            }
        }
    }

    double invasionProbability = (double) numInvasions / (NUM_CITIES * (NUM_CITIES - 1)) * 100;

    printf("The probability of an alien invasion is %.2f%%\n", invasionProbability);

    return 0;
}