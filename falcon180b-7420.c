//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 1000
#define MAX_ALIENS 10000
#define PROBABILITY_THRESHOLD 0.5
#define PROBABILITY_INCREMENT 0.01

typedef struct {
    int x;
    int y;
    int z;
} Vector3;

typedef struct {
    Vector3 position;
    Vector3 velocity;
} Alien;

typedef struct {
    int x;
    int y;
    int z;
} Planet;

int main() {
    srand(time(NULL));

    int numPlanets = rand() % MAX_PLANETS + 1;
    Planet planets[numPlanets];

    for (int i = 0; i < numPlanets; i++) {
        planets[i].x = rand() % MAX_PLANETS + 1;
        planets[i].y = rand() % MAX_PLANETS + 1;
        planets[i].z = rand() % MAX_PLANETS + 1;
    }

    int numAliens = rand() % MAX_ALIENS + 1;
    Alien aliens[numAliens];

    for (int i = 0; i < numAliens; i++) {
        aliens[i].position.x = rand() % MAX_PLANETS + 1;
        aliens[i].position.y = rand() % MAX_PLANETS + 1;
        aliens[i].position.z = rand() % MAX_PLANETS + 1;

        aliens[i].velocity.x = rand() % 10 - 5;
        aliens[i].velocity.y = rand() % 10 - 5;
        aliens[i].velocity.z = rand() % 10 - 5;
    }

    float probability = 0;

    for (int i = 0; i < numPlanets; i++) {
        for (int j = 0; j < numAliens; j++) {
            float dx = planets[i].x - aliens[j].position.x;
            float dy = planets[i].y - aliens[j].position.y;
            float dz = planets[i].z - aliens[j].position.z;

            float distance = sqrt(dx * dx + dy * dy + dz * dz);

            if (distance < 10) {
                probability += PROBABILITY_INCREMENT;
            }
        }
    }

    if (probability >= PROBABILITY_THRESHOLD) {
        printf("Invasion imminent! Probability: %.2f%%\n", probability * 100);
    } else {
        printf("No invasion detected. Probability: %.2f%%\n", probability * 100);
    }

    return 0;
}