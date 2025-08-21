//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 5
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

typedef struct {
    double x, y, vx, vy, mass;
} planet_t;

void print_planets(planet_t planets[]) {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        int x_index = (int)(SCREEN_WIDTH * planets[i].x / 1000.0);
        int y_index = (int)(SCREEN_HEIGHT * (SCREEN_HEIGHT - planets[i].y / 1000.0) / 1000.0);
        printf("(%d, %d) [%3.2f, %3.2f] [%3.2f] %c", x_index, y_index, planets[i].x, planets[i].y, planets[i].mass, i == NUM_PLANETS - 1 ? '\n' : ' ');
    }
}

void gravity(planet_t planets[], int index) {
    double total_x = 0.0, total_y = 0.0;
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        if (i != index) {
            double dx = planets[index].x - planets[i].x;
            double dy = planets[index].y - planets[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = planets[index].mass * planets[i].mass / (distance * distance);
            total_x += force * dx;
            total_y += force * dy;
        }
    }
    planets[index].vx += total_x / planets[index].mass;
    planets[index].vy += total_y / planets[index].mass;
}

int main() {
    srand(time(NULL));

    planet_t planets[NUM_PLANETS];

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % 1001;
        planets[i].y = rand() % 1001;
        planets[i].mass = (double)(rand() % 101 + 100) / 100.0;
        planets[i].vx = (double)(rand() % 11 - 5);
        planets[i].vy = (double)(rand() % 11 - 5);
    }

    int iterations = 1000;

    printf("Iterations: %d\n", iterations);
    printf("---------------------------------------------------\n");

    for (int step = 0; step < iterations; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            gravity(planets, i);
        }

        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].x += planets[i].vx;
            planets[i].y += planets[i].vy;
        }

        if (step % 100 == 0) {
            system("clear");
            print_planets(planets);
        }
    }

    print_planets(planets);

    return 0;
}