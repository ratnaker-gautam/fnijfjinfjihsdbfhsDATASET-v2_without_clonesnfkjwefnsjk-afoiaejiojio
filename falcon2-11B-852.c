//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED -10
#define MAX_ANGLE 45
#define MIN_ANGLE -45

#define MAX_DISTANCE 100
#define MIN_DISTANCE 0

typedef struct {
    int x;
    int y;
    int angle;
    int speed;
} Vehicle;

int main() {
    Vehicle vehicle;
    vehicle.x = 50;
    vehicle.y = 50;
    vehicle.angle = 0;
    vehicle.speed = 0;

    int key;
    bool running = true;

    while (running) {
        // Update vehicle position
        vehicle.x += (vehicle.speed * sin(vehicle.angle));
        vehicle.y += (vehicle.speed * cos(vehicle.angle));

        // Update vehicle angle based on arrow key input
        if (getch() == 'w') {
            vehicle.angle += MAX_ANGLE;
        } else if (getch() =='s') {
            vehicle.angle -= MAX_ANGLE;
        } else if (getch() == 'a') {
            vehicle.angle += MIN_ANGLE;
        } else if (getch() == 'd') {
            vehicle.angle -= MIN_ANGLE;
        }

        // Update vehicle speed based on arrow key input
        if (getch() == 'j') {
            vehicle.speed += MAX_SPEED;
        } else if (getch() == 'l') {
            vehicle.speed -= MAX_SPEED;
        } else if (getch() == 'k') {
            vehicle.speed += MIN_SPEED;
        } else if (getch() == 'u') {
            vehicle.speed -= MIN_SPEED;
        }

        // Limit vehicle speed and angle
        if (vehicle.speed < MIN_SPEED) {
            vehicle.speed = MIN_SPEED;
        } else if (vehicle.speed > MAX_SPEED) {
            vehicle.speed = MAX_SPEED;
        }
        if (vehicle.angle < MIN_ANGLE) {
            vehicle.angle = MIN_ANGLE;
        } else if (vehicle.angle > MAX_ANGLE) {
            vehicle.angle = MAX_ANGLE;
        }

        // Update vehicle position and angle
        vehicle.x = (vehicle.x + (vehicle.speed * sin(vehicle.angle)));
        vehicle.y = (vehicle.y + (vehicle.speed * cos(vehicle.angle)));

        // Print vehicle position and angle
        printf("Vehicle Position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Vehicle Angle: %d\n", vehicle.angle);
        printf("Vehicle Speed: %d\n", vehicle.speed);

        // Delay between updates
        usleep(1000);
    }

    return 0;
}