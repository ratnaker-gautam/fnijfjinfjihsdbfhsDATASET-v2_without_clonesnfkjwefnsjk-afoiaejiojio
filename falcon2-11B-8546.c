//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int throttle;
    int roll;
    int pitch;
    int yaw;
} Drone;

void init_drone(Drone* drone) {
    drone->throttle = 0;
    drone->roll = 0;
    drone->pitch = 0;
    drone->yaw = 0;
}

void update_drone(Drone* drone) {
    if (drone->throttle < 0) {
        drone->throttle += 1;
    } else if (drone->throttle > 0) {
        drone->throttle -= 1;
    }

    if (drone->roll < 0) {
        drone->roll += 1;
    } else if (drone->roll > 0) {
        drone->roll -= 1;
    }

    if (drone->pitch < 0) {
        drone->pitch += 1;
    } else if (drone->pitch > 0) {
        drone->pitch -= 1;
    }

    if (drone->yaw < 0) {
        drone->yaw += 1;
    } else if (drone->yaw > 0) {
        drone->yaw -= 1;
    }
}

int main() {
    Drone drone;
    init_drone(&drone);

    printf("Initial throttle: %d\n", drone.throttle);
    printf("Initial roll: %d\n", drone.roll);
    printf("Initial pitch: %d\n", drone.pitch);
    printf("Initial yaw: %d\n", drone.yaw);

    while (1) {
        update_drone(&drone);

        printf("Throttle: %d\n", drone.throttle);
        printf("Roll: %d\n", drone.roll);
        printf("Pitch: %d\n", drone.pitch);
        printf("Yaw: %d\n", drone.yaw);
    }

    return 0;
}