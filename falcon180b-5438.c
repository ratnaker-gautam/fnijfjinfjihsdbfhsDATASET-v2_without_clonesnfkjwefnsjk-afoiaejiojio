//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 0.1
#define TURN_RADIUS 3

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct vehicle {
    int x, y;
    enum direction dir;
};

void init_screen(void) {
    system("clear");
    printf("+---+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("-----+");
    }
    printf("\n");
}

void draw_screen(struct vehicle *vehicle) {
    init_screen();
    switch (vehicle->dir) {
        case UP:
            printf("   /\\\n");
            break;
        case DOWN:
            printf("  /  \n");
            break;
        case LEFT:
            printf(" /   \n");
            break;
        case RIGHT:
            printf("\\   \n");
            break;
    }
}

void move_vehicle(struct vehicle *vehicle) {
    switch (vehicle->dir) {
        case UP:
            vehicle->y -= SPEED;
            break;
        case DOWN:
            vehicle->y += SPEED;
            break;
        case LEFT:
            vehicle->x -= SPEED;
            break;
        case RIGHT:
            vehicle->x += SPEED;
            break;
    }
}

void turn_vehicle(struct vehicle *vehicle, enum direction direction) {
    vehicle->dir = direction;
}

int main() {
    srand(time(NULL));
    struct vehicle vehicle = {.x = rand() % WIDTH,.y = rand() % HEIGHT,.dir = UP};
    enum direction directions[] = {UP, DOWN, LEFT, RIGHT};

    while (1) {
        draw_screen(&vehicle);
        int choice = rand() % 4;
        turn_vehicle(&vehicle, directions[choice]);
        move_vehicle(&vehicle);
        usleep(100000);
    }

    return 0;
}