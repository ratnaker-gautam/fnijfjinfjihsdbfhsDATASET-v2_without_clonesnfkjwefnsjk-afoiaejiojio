//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 10
#define MAX_SPEED 60
#define MIN_SPEED 30

#define JAM_PROBABILITY 0.05

typedef struct {
    int lane;
    int position;
    int speed;
    int jam;
} Car;

static Car cars[NUM_THREADS];

static void *move_car(void *arg) {
    int lane = ((Car *)arg)->lane;
    int position = ((Car *)arg)->position;
    int speed = ((Car *)arg)->speed;
    int jam = ((Car *)arg)->jam;
    int i;

    while (1) {
        sleep(1);
        for (i = 0; i < NUM_THREADS; i++) {
            if (cars[i].lane == lane && cars[i].position == position && cars[i].speed == speed && cars[i].jam == jam) {
                return;
            }
        }

        if (rand() % 100 < JAM_PROBABILITY) {
            jam = 1;
        } else {
            jam = 0;
        }

        cars[lane * NUM_THREADS + position].speed += rand() % 10 - 5;
        if (cars[lane * NUM_THREADS + position].speed < MIN_SPEED) {
            cars[lane * NUM_THREADS + position].speed = MIN_SPEED;
        } else if (cars[lane * NUM_THREADS + position].speed > MAX_SPEED) {
            cars[lane * NUM_THREADS + position].speed = MAX_SPEED;
        }

        cars[lane * NUM_THREADS + position].jam = jam;
    }
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int lane;

    for (i = 0; i < NUM_THREADS; i++) {
        cars[i].lane = rand() % 4;
        cars[i].position = rand() % 50;
        cars[i].speed = rand() % 100 + 30;
        cars[i].jam = 0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void *)&cars[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        printf("%d %d %d %d\n", cars[i].lane, cars[i].position, cars[i].speed, cars[i].jam);
    }

    return 0;
}