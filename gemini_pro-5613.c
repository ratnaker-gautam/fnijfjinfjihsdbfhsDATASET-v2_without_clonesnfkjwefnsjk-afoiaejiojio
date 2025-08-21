//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DRONE_MAX_SPEED 100
#define DRONE_MAX_HEIGHT 1000
#define DRONE_MAX_DISTANCE 5000

typedef struct {
    int x;
    int y;
    int z;
} drone_position;

typedef struct {
    int speed;
    int height;
    int distance;
    drone_position position;
} drone_status;

void drone_init(drone_status *drone) {
    drone->speed = 0;
    drone->height = 0;
    drone->distance = 0;
    drone->position.x = 0;
    drone->position.y = 0;
    drone->position.z = 0;
}

void drone_takeoff(drone_status *drone) {
    if (drone->height == 0) {
        drone->height = 1;
    }
}

void drone_land(drone_status *drone) {
    if (drone->height > 0) {
        drone->height = 0;
    }
}

void drone_move_forward(drone_status *drone, int speed) {
    if (drone->speed + speed <= DRONE_MAX_SPEED && drone->distance + speed <= DRONE_MAX_DISTANCE) {
        drone->speed += speed;
        drone->distance += speed;
        drone->position.x += speed;
    }
}

void drone_move_backward(drone_status *drone, int speed) {
    if (drone->speed - speed >= 0 && drone->distance - speed >= 0) {
        drone->speed -= speed;
        drone->distance -= speed;
        drone->position.x -= speed;
    }
}

void drone_move_left(drone_status *drone, int speed) {
    if (drone->speed + speed <= DRONE_MAX_SPEED && drone->distance + speed <= DRONE_MAX_DISTANCE) {
        drone->speed += speed;
        drone->distance += speed;
        drone->position.y += speed;
    }
}

void drone_move_right(drone_status *drone, int speed) {
    if (drone->speed - speed >= 0 && drone->distance - speed >= 0) {
        drone->speed -= speed;
        drone->distance -= speed;
        drone->position.y -= speed;
    }
}

void drone_move_up(drone_status *drone, int speed) {
    if (drone->height + speed <= DRONE_MAX_HEIGHT) {
        drone->height += speed;
        drone->position.z += speed;
    }
}

void drone_move_down(drone_status *drone, int speed) {
    if (drone->height - speed >= 0) {
        drone->height -= speed;
        drone->position.z -= speed;
    }
}

void drone_print_status(drone_status *drone) {
    printf("Speed: %d\n", drone->speed);
    printf("Height: %d\n", drone->height);
    printf("Distance: %d\n", drone->distance);
    printf("Position: (%d, %d, %d)\n", drone->position.x, drone->position.y, drone->position.z);
}

int main() {
    drone_status drone;
    drone_init(&drone);

    drone_takeoff(&drone);
    drone_move_forward(&drone, 50);
    drone_move_left(&drone, 25);
    drone_move_up(&drone, 50);
    drone_move_backward(&drone, 25);
    drone_move_right(&drone, 25);
    drone_move_down(&drone, 50);
    drone_land(&drone);

    drone_print_status(&drone);

    return 0;
}