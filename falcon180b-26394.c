//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 50
#define G 0.1

struct planet {
    int x, y;
    int vx, vy;
    int mass;
};

void init_planet(struct planet* p, int x, int y) {
    p->x = x;
    p->y = y;
    p->vx = 0;
    p->vy = 0;
    p->mass = rand() % 10 + 1;
}

void move_planet(struct planet* p, int dt) {
    p->vx += (p->mass * G * dt) / 1000;
    p->vy += (p->mass * G * dt) / 1000;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

int main() {
    srand(time(NULL));

    struct planet planets[SIZE];
    int i;

    for (i = 0; i < SIZE; i++) {
        init_planet(&planets[i], rand() % SIZE, rand() % SIZE);
    }

    while (1) {
        int dt = 10;
        int collision_count = 0;

        for (i = 0; i < SIZE; i++) {
            move_planet(&planets[i], dt);

            int j;
            for (j = 0; j < SIZE; j++) {
                if (i!= j && planets[i].x == planets[j].x && planets[i].y == planets[j].y) {
                    planets[i].x = rand() % SIZE;
                    planets[i].y = rand() % SIZE;
                    planets[j].x = rand() % SIZE;
                    planets[j].y = rand() % SIZE;
                    collision_count++;
                }
            }
        }

        if (collision_count == 0) {
            break;
        }
    }

    return 0;
}