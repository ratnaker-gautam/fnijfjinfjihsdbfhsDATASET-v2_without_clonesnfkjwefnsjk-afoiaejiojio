//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 100000
#define MAX_ALIEN_SHIPS 1000
#define ALIEN_PROBABILITY 0.0001
#define DELTA_T 100
#define SIM_TIME 1000000

typedef struct {
    int x, y;
    int resources;
} planet_t;

typedef struct {
    int x, y;
    int num_ships;
} alien_ship_t;

planet_t planets[MAX_PLANETS];
alien_ship_t alien_ships[MAX_ALIEN_SHIPS];

void generate_planets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = rand() % MAX_PLANETS;
        planets[i].y = rand() % MAX_PLANETS;
        planets[i].resources = rand() % 100;
    }
}

void generate_aliens() {
    for (int i = 0; i < MAX_ALIEN_SHIPS; i++) {
        alien_ships[i].x = rand() % MAX_PLANETS;
        alien_ships[i].y = rand() % MAX_PLANETS;
        alien_ships[i].num_ships = 1 + rand() % 5;
    }
}

void check_collision(int px, int py, int p_resources, int ax, int ay, int a_num_ships) {
    for (int i = 0; i < a_num_ships; i++) {
        if (ax == px && ay == py) {
            p_resources -= 50;
            a_num_ships--;
            break;
        }
    }
}

void simulate() {
    srand(time(NULL));
    generate_planets();
    generate_aliens();

    int alien_invasion_probability = 0;
    int num_collisions = 0;

    clock_t start = clock();

    for (int t = 0; t < SIM_TIME; t += DELTA_T) {
        for (int i = 0; i < MAX_ALIEN_SHIPS; i++) {
            alien_ships[i].x += rand() % 3 - 1;
            alien_ships[i].y += rand() % 3 - 1;

            check_collision(planets[alien_ships[i].x].x, planets[alien_ships[i].x].y, planets[alien_ships[i].x].resources, alien_ships[i].x, alien_ships[i].y, alien_ships[i].num_ships);

            if (planets[alien_ships[i].x].resources <= 0) {
                alien_invasion_probability++;
                num_collisions++;
                break;
            }
        }

        for (int i = 0; i < MAX_PLANETS; i++) {
            planets[i].resources += rand() % 10;
        }
    }

    clock_t end = clock();
    double elapsed_time = (end - start) / (double) CLOCKS_PER_SEC;
    double alien_invasion_chance = (double) alien_invasion_probability / MAX_PLANETS;

    printf("Simulation time: %.2fs\n", elapsed_time);
    printf("Total collisions: %d\n", num_collisions);
    printf("Alien invasion probability: %.6f\n", alien_invasion_chance);
}

int main() {
    simulate();
    return 0;
}