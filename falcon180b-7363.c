//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define GRAVITY 1
#define JUMP_HEIGHT 5
#define JUMP_SPEED -15

typedef struct {
    int x, y;
    int width, height;
} Rect;

typedef struct {
    int x, y;
    int speedX, speedY;
    int jumpHeight;
    int gravity;
    Rect body;
} Vehicle;

void drawVehicle(Vehicle* vehicle) {
    int i;
    for (i = 0; i < HEIGHT; i++) {
        printf(" ");
    }
    printf("\r");
    for (i = 0; i < vehicle->body.width; i++) {
        printf("#");
    }
}

void moveVehicle(Vehicle* vehicle) {
    vehicle->x += vehicle->speedX;
    vehicle->y += vehicle->speedY;
    if (vehicle->y >= HEIGHT - vehicle->body.height) {
        vehicle->speedY = 0;
        vehicle->y = HEIGHT - vehicle->body.height;
    }
}

void jumpVehicle(Vehicle* vehicle) {
    if (vehicle->y == HEIGHT - vehicle->body.height && vehicle->speedY == 0) {
        vehicle->speedY = -JUMP_SPEED;
        vehicle->jumpHeight = JUMP_HEIGHT;
    }
}

void updateVehicle(Vehicle* vehicle) {
    if (vehicle->jumpHeight > 0) {
        vehicle->jumpHeight--;
        vehicle->y -= vehicle->jumpHeight;
    }
    moveVehicle(vehicle);
}

void main() {
    srand(time(NULL));
    int running = 1;
    Vehicle vehicle = {0};
    vehicle.body.x = rand() % WIDTH;
    vehicle.body.y = HEIGHT - vehicle.body.height;
    vehicle.body.width = 5;
    vehicle.body.height = 5;
    vehicle.speedX = SPEED;
    vehicle.speedY = 0;
    vehicle.jumpHeight = 0;
    vehicle.gravity = GRAVITY;

    while (running) {
        system("clear");
        drawVehicle(&vehicle);
        updateVehicle(&vehicle);
        usleep(100000);
    }
}