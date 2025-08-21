//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DRONE_SPEED 10
#define DRONE_MAX_HEIGHT 100
#define DRONE_MIN_HEIGHT 0

void fly_drone(int speed, int height) {
    printf("Flying drone at %d meters per second at a height of %d meters\n", speed, height);
}

void land_drone() {
    printf("Landing drone safely\n");
}

int main() {
    srand(time(NULL));

    int speed = DRONE_SPEED;
    int height = rand() % (DRONE_MAX_HEIGHT - DRONE_MIN_HEIGHT) + DRONE_MIN_HEIGHT;

    while (1) {
        system("clear");
        printf("Current drone status:\n");
        printf("- Speed: %d meters per second\n", speed);
        printf("- Height: %d meters\n", height);

        int choice = rand() % 4;

        switch (choice) {
            case 0:
                printf("You decide to fly the drone forward.\n");
                fly_drone(speed, height);
                break;
            case 1:
                printf("You decide to fly the drone backward.\n");
                fly_drone(-speed, height);
                break;
            case 2:
                printf("You decide to fly the drone left.\n");
                fly_drone(-speed, height);
                break;
            case 3:
                printf("You decide to fly the drone right.\n");
                fly_drone(speed, height);
                break;
            default:
                printf("You do not make any decisions.\n");
        }

        if (height <= DRONE_MIN_HEIGHT) {
            land_drone();
        }

        if (speed > 0) {
            speed--;
        } else if (speed < 0) {
            speed++;
        }

        if (height > DRONE_MIN_HEIGHT) {
            height--;
        } else {
            height++;
        }
    }

    return 0;
}