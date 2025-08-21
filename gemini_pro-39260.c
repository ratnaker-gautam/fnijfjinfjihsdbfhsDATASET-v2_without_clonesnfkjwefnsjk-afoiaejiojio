//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STARS 1000
#define MAX_PLANETS 100
#define MAX_SHIPS 10

typedef struct {
    int x, y, z;
} vector;

typedef struct {
    vector position;
    float mass;
    float radius;
} star;

typedef struct {
    vector position;
    float mass;
    float radius;
    star* parent_star;
} planet;

typedef struct {
    vector position;
    vector velocity;
    float mass;
    int crew;
    int fuel;
} ship;

star stars[MAX_STARS];
planet planets[MAX_PLANETS];
ship ships[MAX_SHIPS];

int main() {
    srand(time(NULL));

    // Generate stars
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].position.x = rand() % 10000;
        stars[i].position.y = rand() % 10000;
        stars[i].position.z = rand() % 10000;
        stars[i].mass = rand() % 10000;
        stars[i].radius = rand() % 100;
    }

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].position.x = rand() % 10000;
        planets[i].position.y = rand() % 10000;
        planets[i].position.z = rand() % 10000;
        planets[i].mass = rand() % 10000;
        planets[i].radius = rand() % 100;
        planets[i].parent_star = &stars[rand() % MAX_STARS];
    }

    // Generate ships
    for (int i = 0; i < MAX_SHIPS; i++) {
        ships[i].position.x = rand() % 10000;
        ships[i].position.y = rand() % 10000;
        ships[i].position.z = rand() % 10000;
        ships[i].velocity.x = rand() % 100;
        ships[i].velocity.y = rand() % 100;
        ships[i].velocity.z = rand() % 100;
        ships[i].mass = rand() % 10000;
        ships[i].crew = rand() % 100;
        ships[i].fuel = rand() % 10000;
    }

    // Main game loop
    while (1) {
        // Update stars
        for (int i = 0; i < MAX_STARS; i++) {
            // Apply gravity to stars
            for (int j = 0; j < MAX_STARS; j++) {
                if (i == j) continue;
                vector gravity;
                gravity.x = stars[j].position.x - stars[i].position.x;
                gravity.y = stars[j].position.y - stars[i].position.y;
                gravity.z = stars[j].position.z - stars[i].position.z;
                float distance = sqrt(gravity.x * gravity.x + gravity.y * gravity.y + gravity.z * gravity.z);
                float force = stars[j].mass * stars[i].mass / (distance * distance);
                stars[i].position.x += gravity.x * force / stars[i].mass;
                stars[i].position.y += gravity.y * force / stars[i].mass;
                stars[i].position.z += gravity.z * force / stars[i].mass;
            }
        }

        // Update planets
        for (int i = 0; i < MAX_PLANETS; i++) {
            // Apply gravity to planets
            for (int j = 0; j < MAX_STARS; j++) {
                vector gravity;
                gravity.x = stars[j].position.x - planets[i].position.x;
                gravity.y = stars[j].position.y - planets[i].position.y;
                gravity.z = stars[j].position.z - planets[i].position.z;
                float distance = sqrt(gravity.x * gravity.x + gravity.y * gravity.y + gravity.z * gravity.z);
                float force = stars[j].mass * planets[i].mass / (distance * distance);
                planets[i].position.x += gravity.x * force / planets[i].mass;
                planets[i].position.y += gravity.y * force / planets[i].mass;
                planets[i].position.z += gravity.z * force / planets[i].mass;
            }

            // Apply gravity to planets from other planets
            for (int j = 0; j < MAX_PLANETS; j++) {
                if (i == j) continue;
                vector gravity;
                gravity.x = planets[j].position.x - planets[i].position.x;
                gravity.y = planets[j].position.y - planets[i].position.y;
                gravity.z = planets[j].position.z - planets[i].position.z;
                float distance = sqrt(gravity.x * gravity.x + gravity.y * gravity.y + gravity.z * gravity.z);
                float force = planets[j].mass * planets[i].mass / (distance * distance);
                planets[i].position.x += gravity.x * force / planets[i].mass;
                planets[i].position.y += gravity.y * force / planets[i].mass;
                planets[i].position.z += gravity.z * force / planets[i].mass;
            }
        }

        // Update ships
        for (int i = 0; i < MAX_SHIPS; i++) {
            // Apply gravity to ships
            for (int j = 0; j < MAX_STARS; j++) {
                vector gravity;
                gravity.x = stars[j].position.x - ships[i].position.x;
                gravity.y = stars[j].position.y - ships[i].position.y;
                gravity.z = stars[j].position.z - ships[i].position.z;
                float distance = sqrt(gravity.x * gravity.x + gravity.y * gravity.y + gravity.z * gravity.z);
                float force = stars[j].mass * ships[i].mass / (distance * distance);
                ships[i].position.x += gravity.x * force / ships[i].mass;
                ships[i].position.y += gravity.y * force / ships[i].mass;
                ships[i].position.z += gravity.z * force / ships[i].mass;
            }

            // Apply gravity to ships from other ships
            for (int j = 0; j < MAX_SHIPS; j++) {
                if (i == j) continue;
                vector gravity;
                gravity.x = ships[j].position.x - ships[i].position.x;
                gravity.y = ships[j].position.y - ships[i].position.y;
                gravity.z = ships[j].position.z - ships[i].position.z;
                float distance = sqrt(gravity.x * gravity.x + gravity.y * gravity.y + gravity.z * gravity.z);
                float force = ships[j].mass * ships[i].mass / (distance * distance);
                ships[i].position.x += gravity.x * force / ships[i].mass;
                ships[i].position.y += gravity.y * force / ships[i].mass;
                ships[i].position.z += gravity.z * force / ships[i].mass;
            }

            // Update ship velocity
            ships[i].velocity.x += ships[i].position.x * ships[i].mass;
            ships[i].velocity.y += ships[i].position.y * ships[i].mass;
            ships[i].velocity.z += ships[i].position.z * ships[i].mass;
        }
    }

    return 0;
}