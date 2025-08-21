//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000
#define NUM_ALIENS 100
#define NUM_CITIES 50

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    int radius;
} Circle;

typedef struct {
    int x;
    int y;
    int population;
} City;

void generateCities(City cities[], int numCities) {
    srand(time(NULL));
    for (int i = 0; i < numCities; i++) {
        cities[i].x = rand() % 1000;
        cities[i].y = rand() % 1000;
        cities[i].population = rand() % 5000 + 1000;
    }
}

void generateAliens(Circle aliens[], int numAliens) {
    srand(time(NULL));
    for (int i = 0; i < numAliens; i++) {
        aliens[i].center.x = rand() % 1000;
        aliens[i].center.y = rand() % 1000;
        aliens[i].radius = rand() % 500 + 50;
    }
}

int isCityInCircle(City city, Circle circle) {
    int dx = city.x - circle.center.x;
    int dy = city.y - circle.center.y;
    return (dx * dx + dy * dy) <= circle.radius * circle.radius;
}

int main() {
    City cities[NUM_CITIES];
    Circle aliens[NUM_ALIENS];

    generateCities(cities, NUM_CITIES);
    generateAliens(aliens, NUM_ALIENS);

    int numInvasions = 0;

    for (int i = 0; i < NUM_TRIALS; i++) {
        for (int j = 0; j < NUM_ALIENS; j++) {
            for (int k = 0; k < NUM_CITIES; k++) {
                if (isCityInCircle(cities[k], aliens[j])) {
                    numInvasions++;
                    break;
                }
            }
        }
    }

    double invasionProbability = (double) numInvasions / (NUM_TRIALS * NUM_CITIES * NUM_ALIENS);

    printf("Invasion probability: %.2f%%\n", invasionProbability * 100);

    return 0;
}