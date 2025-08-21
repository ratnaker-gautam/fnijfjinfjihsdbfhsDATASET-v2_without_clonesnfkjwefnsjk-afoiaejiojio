//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 10
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

typedef struct {
    double x, y, vx, vy, mass;
} planet;

void init_planets(planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = rand() % (SCREEN_WIDTH / 2) * 2 + SCREEN_WIDTH / 4;
        planets[i].y = rand() % (SCREEN_HEIGHT / 2) * 2 + SCREEN_HEIGHT / 4;
        planets[i].vx = (rand() % 3 - 1) * 0.1;
        planets[i].vy = (rand() % 3 - 1) * 0.1;
        planets[i].mass = rand() % 5 + 5;
    }
}

void gravity(planet *planet1, planet *planet2) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double distance = sqrt(dx * dx + dy * dy);

    double force = planet1->mass * planet2->mass / (distance * distance);

    planet1->vx += (dx / distance) * force;
    planet1->vy += (dy / distance) * force;

    planet2->vx -= (dx / distance) * force;
    planet2->vy -= (dy / distance) * force;
}

void update_positions(planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = i + 1; j < MAX_PLANETS; j++) {
            gravity(&planets[i], &planets[j]);
        }

        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
    }
}

void print_screen(planet planets[]) {
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            int planet_index = -1;

            for (int k = 0; k < MAX_PLANETS; k++) {
                if ((j >= planets[k].x - 1) && (j <= planets[k].x + 1) &&
                    (i >= planets[k].y - 1) && (i <= planets[k].y + 1)) {
                    planet_index = k;
                    break;
                }
            }

            if (planet_index != -1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    planet planets[MAX_PLANETS];

    init_planets(planets);

    for (int i = 0; i < 100; i++) {
        update_positions(planets);
        print_screen(planets);
        fflush(stdout);
        fgetc(stdin);
    }

    return 0;
}