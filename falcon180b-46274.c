//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_DIRECTIONS 4
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int direction;
    int speed;
} Robot;

void init_robot(Robot *r) {
    r->x = rand() % 20 + 1;
    r->y = rand() % 20 + 1;
    r->direction = rand() % MAX_DIRECTIONS;
    r->speed = rand() % MAX_SPEED + 1;
}

void move_robot(Robot *r) {
    switch(r->direction) {
        case 0: // Up
            r->y -= r->speed;
            break;
        case 1: // Down
            r->y += r->speed;
            break;
        case 2: // Left
            r->x -= r->speed;
            break;
        case 3: // Right
            r->x += r->speed;
            break;
    }
}

void print_robot(Robot r) {
    printf("Robot at (%d, %d) moving %s at speed %d\n", r.x, r.y, ((r.direction + 1) % MAX_DIRECTIONS)? ((r.direction + 1) % MAX_DIRECTIONS) : MAX_DIRECTIONS, r.speed);
}

int main() {
    srand(time(NULL));
    Robot robots[MAX_ROBOTS];
    int num_robots = rand() % (MAX_ROBOTS - 1) + 1;

    for(int i = 0; i < num_robots; i++) {
        init_robot(&robots[i]);
    }

    while(1) {
        system("clear");
        for(int i = 0; i < num_robots; i++) {
            print_robot(robots[i]);
            move_robot(&robots[i]);
        }
        usleep(100000);
    }

    return 0;
}