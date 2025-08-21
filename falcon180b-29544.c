//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_RANGE 50
#define FORWARD_RANGE 100

typedef struct {
    int speed;
    int turn;
} Vehicle;

void moveVehicle(Vehicle *vehicle, int speed, int turn) {
    vehicle->speed = speed;
    vehicle->turn = turn;
}

void turnVehicle(Vehicle *vehicle, int turn) {
    vehicle->turn += turn;
    if (vehicle->turn > TURN_RANGE) {
        vehicle->turn = TURN_RANGE;
    } else if (vehicle->turn < -TURN_RANGE) {
        vehicle->turn = -TURN_RANGE;
    }
}

void moveForward(Vehicle *vehicle, int distance) {
    int speed = vehicle->speed;
    int turn = vehicle->turn;

    if (speed > 0) {
        printf("Moving forward at %d km/h with a turn of %d degrees.\n", speed, turn);
    } else {
        printf("Not moving.\n");
    }

    if (distance <= FORWARD_RANGE) {
        if (turn == 0) {
            printf("Moving straight ahead.\n");
        } else if (turn > 0) {
            printf("Turning right.\n");
        } else {
            printf("Turning left.\n");
        }
    } else {
        printf("Cannot move forward more than %d meters.\n", FORWARD_RANGE);
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicle;
    moveVehicle(&vehicle, rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED, rand() % TURN_RANGE - TURN_RANGE / 2);

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Change speed\n");
        printf("5. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int distance;
                printf("Enter the distance to move forward (in meters): ");
                scanf("%d", &distance);
                moveForward(&vehicle, distance);
                break;
            case 2:
                turnVehicle(&vehicle, -10);
                break;
            case 3:
                turnVehicle(&vehicle, 10);
                break;
            case 4:
                vehicle.speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
                printf("New speed: %d km/h\n", vehicle.speed);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}