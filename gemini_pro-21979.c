//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int speed;
    int direction;
} Car;

typedef struct {
    Car cars[2];
    int num_cars;
} World;

void init_world(World *world) {
    world->num_cars = 2;
    world->cars[0].position.x = 0;
    world->cars[0].position.y = 0;
    world->cars[0].speed = 1;
    world->cars[0].direction = 0;
    world->cars[1].position.x = 10;
    world->cars[1].position.y = 10;
    world->cars[1].speed = 1;
    world->cars[1].direction = 1;
}

void print_world(World *world) {
    for (int i = 0; i < world->num_cars; i++) {
        printf("Car %d: (%d, %d)\n", i, world->cars[i].position.x, world->cars[i].position.y);
    }
}

void update_world(World *world) {
    for (int i = 0; i < world->num_cars; i++) {
        switch (world->cars[i].direction) {
            case 0:
                world->cars[i].position.x += world->cars[i].speed;
                break;
            case 1:
                world->cars[i].position.y += world->cars[i].speed;
                break;
            case 2:
                world->cars[i].position.x -= world->cars[i].speed;
                break;
            case 3:
                world->cars[i].position.y -= world->cars[i].speed;
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    World world;
    init_world(&world);

    while (TRUE) {
        print_world(&world);
        update_world(&world);
    }

    return 0;
}