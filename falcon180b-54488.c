//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} vehicle_t;

void draw_vehicle(vehicle_t *vehicle) {
    int i;
    for (i = 0; i < vehicle->speed; i++) {
        printf("-");
    }
    printf("+");
}

void move_vehicle(vehicle_t *vehicle) {
    int i;
    for (i = 0; i < vehicle->speed; i++) {
        printf(" ");
    }
    printf("+");
}

void turn_left(vehicle_t *vehicle) {
    vehicle->direction -= 1;
    if (vehicle->direction < 0) {
        vehicle->direction = 3;
    }
}

void turn_right(vehicle_t *vehicle) {
    vehicle->direction += 1;
    if (vehicle->direction > 3) {
        vehicle->direction = 0;
    }
}

void accelerate(vehicle_t *vehicle) {
    if (vehicle->speed < 5) {
        vehicle->speed++;
    }
}

void brake(vehicle_t *vehicle) {
    if (vehicle->speed > 0) {
        vehicle->speed--;
    }
}

int main() {
    srand(time(NULL));

    vehicle_t vehicle;
    vehicle.x = rand() % WIDTH;
    vehicle.y = rand() % HEIGHT;
    vehicle.speed = rand() % 6;
    vehicle.direction = rand() % 4;

    char key;
    while (1) {
        system("clear");
        printf("Remote Control Vehicle Simulation\n");
        printf("Press 'a' to accelerate, 'b' to brake, 'l' to turn left, 'r' to turn right.\n");
        printf("Press any other key to exit.\n");
        printf("Current position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Current speed: %d\n", vehicle.speed);
        printf("Current direction: %d\n", vehicle.direction);

        key = getchar();
        if (key == 'a' || key == 'A') {
            accelerate(&vehicle);
        } else if (key == 'b' || key == 'B') {
            brake(&vehicle);
        } else if (key == 'l' || key == 'L') {
            turn_left(&vehicle);
        } else if (key == 'r' || key == 'R') {
            turn_right(&vehicle);
        } else {
            break;
        }

        draw_vehicle(&vehicle);
        move_vehicle(&vehicle);

        usleep(100000);
    }

    return 0;
}