//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_SPEED 100
#define MIN_SPEED 50
#define TURN_RATE 5
#define FORWARD_DISTANCE 10

struct vehicle {
    int speed;
    int direction;
    int position;
};

void *drive_vehicle(void *arg) {
    struct vehicle *vehicle = (struct vehicle *) arg;
    int i = 0;

    while (1) {
        if (vehicle->speed >= MAX_SPEED)
            vehicle->speed = MAX_SPEED;
        else if (vehicle->speed <= MIN_SPEED)
            vehicle->speed = MIN_SPEED;

        if (vehicle->direction == 1) {
            vehicle->position += vehicle->speed;
        } else {
            vehicle->position -= vehicle->speed;
        }

        printf("Vehicle %d is at position %d, traveling at %d km/h\n", i, vehicle->position, vehicle->speed);
        fflush(stdout);
        sleep(1);
        i++;
    }

    return NULL;
}

int main() {
    pthread_t thread_id[3];
    struct vehicle vehicle[3];

    vehicle[0].speed = 60;
    vehicle[0].direction = 1;
    vehicle[0].position = 0;

    vehicle[1].speed = 80;
    vehicle[1].direction = -1;
    vehicle[1].position = 100;

    vehicle[2].speed = 40;
    vehicle[2].direction = 1;
    vehicle[2].position = 200;

    for (int i = 0; i < 3; i++) {
        pthread_create(&thread_id[i], NULL, drive_vehicle, (void *) &vehicle[i]);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}