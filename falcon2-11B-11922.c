//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct planet {
    int mass;
    int radius;
    int x;
    int y;
    int z;
};

void move_planet(struct planet* p, int time) {
    p->x += (rand() % 10) - 5;
    p->y += (rand() % 10) - 5;
    p->z += (rand() % 10) - 5;
    p->x *= 0.99;
    p->y *= 0.99;
    p->z *= 0.99;
}

void update_planet(struct planet* p, int time) {
    p->mass += (rand() % 100) - 50;
    p->radius += (rand() % 10) - 5;
}

void print_planet(struct planet* p) {
    printf("x: %d, y: %d, z: %d\n", p->x, p->y, p->z);
    printf("mass: %d, radius: %d\n", p->mass, p->radius);
}

int main() {
    srand(time(NULL));

    struct planet earth = {1000, 6371, 0, 0, 0};
    struct planet mars = {0, 3396, 0, 0, 0};

    while (1) {
        move_planet(&earth, 100);
        move_planet(&mars, 100);
        update_planet(&earth, 100);
        update_planet(&mars, 100);

        print_planet(&earth);
        print_planet(&mars);

        sleep(1);
    }

    return 0;
}