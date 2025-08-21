//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_LIGHTS 10

typedef struct {
    int id;
    int road;
    int speed;
    int direction;
    int position;
} Car;

typedef struct {
    int id;
    int road;
    int direction;
    int duration;
    int state;
} Light;

int roads[MAX_ROADS];
int lights[MAX_LIGHTS];
Car cars[MAX_CARS];

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % 100;
    }

    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i] = rand() % 100;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % MAX_ROADS;
        cars[i].speed = rand() % 100;
        cars[i].direction = 1;
        cars[i].position = 0;
    }
}

void update() {
    for (int i = 0; i < MAX_CARS; i++) {
        int road = cars[i].road;
        int speed = cars[i].speed;
        int direction = cars[i].direction;
        int position = cars[i].position;

        if (direction == 1) {
            position += speed;
        } else {
            position -= speed;
        }

        if (position >= roads[road]) {
            direction = 0;
            position = roads[road] - speed;
        } else if (position <= 0) {
            direction = 1;
            position = 0;
        }

        cars[i].position = position;
    }
}

void draw() {
    for (int i = 0; i < MAX_CARS; i++) {
        int road = cars[i].road;
        int position = cars[i].position;

        for (int j = 0; j < position; j++) {
            printf("#");
        }

        if (position == roads[road]) {
            printf("X");
        } else {
            printf(" ");
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        update();
        draw();
        printf("\n");
        fflush(stdout);
        usleep(10000);
    }

    return 0;
}