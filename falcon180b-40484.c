//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_CITIES 100
#define INVASION_RATE 0.05
#define DEFENSE_RATE 0.2
#define INITIAL_POPULATION 1000000
#define CITY_SIZE 50000

typedef struct {
    int x;
    int y;
    int population;
} City;

int main() {
    srand(time(NULL));
    int numCities = rand() % MAX_CITIES + 1;
    City cities[MAX_CITIES];
    for (int i = 0; i < numCities; i++) {
        cities[i].x = rand() % 1000;
        cities[i].y = rand() % 1000;
        cities[i].population = INITIAL_POPULATION / numCities;
    }

    int numAliens = rand() % MAX_ALIENS + 1;
    int invadedCities = 0;
    for (int i = 0; i < numAliens; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int distance = 1000000;
        int targetCity = -1;
        for (int j = 0; j < numCities; j++) {
            int dx = abs(cities[j].x - x);
            int dy = abs(cities[j].y - y);
            int d = dx + dy;
            if (d < distance) {
                distance = d;
                targetCity = j;
            }
        }
        if (targetCity!= -1) {
            if (rand() % 100 < INVASION_RATE) {
                invadedCities++;
                cities[targetCity].population -= rand() % CITY_SIZE + 1;
            }
        }
    }

    printf("The aliens invaded %d out of %d cities.\n", invadedCities, numCities);

    return 0;
}