//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20
#define MAX_SPEED 10

typedef struct {
    int x, y;
    int speed;
    int direction; // 1 for right, -1 for left
} Vehicle;

void init(Vehicle *vehicle) {
    vehicle->x = rand() % MAX_SIZE;
    vehicle->y = rand() % MAX_SIZE;
    vehicle->speed = 0;
    vehicle->direction = rand() % 2 == 0? 1 : -1;
}

void move(Vehicle *vehicle) {
    if (vehicle->direction == 1) {
        if (vehicle->x + vehicle->speed < MAX_SIZE) {
            vehicle->x += 1;
        }
    } else {
        if (vehicle->x - vehicle->speed >= 0) {
            vehicle->x -= 1;
        }
    }

    if (vehicle->direction == 1) {
        if (vehicle->y + vehicle->speed < MAX_SIZE) {
            vehicle->y += 1;
        }
    } else {
        if (vehicle->y - vehicle->speed >= 0) {
            vehicle->y -= 1;
        }
    }
}

void turn(Vehicle *vehicle) {
    vehicle->direction *= -1;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Vehicle vehicle;
    init(&vehicle);

    while (1) {
        system("clear");
        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);

        int choice = rand() % 3; // Randomly choose a direction to move

        if (choice == 0) {
            move(&vehicle);
        } else if (choice == 1) {
            turn(&vehicle);
        } else {
            move(&vehicle);
            turn(&vehicle);
        }

        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}