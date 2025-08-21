//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define MAX_CARS 10

typedef struct {
    int id;
    int direction;
    int position;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].direction = 1;
        cars[i].position = 0;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].direction == 1) {
            if (cars[i].position < 5) {
                cars[i].position++;
            } else {
                cars[i].direction = 0;
            }
        } else if (cars[i].direction == 0) {
            if (cars[i].position > 0) {
                cars[i].position--;
            } else {
                cars[i].direction = 1;
            }
        }
    }
}

void displayCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d is at position %d\n", cars[i].id, cars[i].position);
    }
}

void changeLight(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("The traffic light is red.\n");
            break;
        case YELLOW_LIGHT:
            printf("The traffic light is yellow.\n");
            break;
        case GREEN_LIGHT:
            printf("The traffic light is green.\n");
            break;
        default:
            printf("Invalid light.\n");
            break;
    }
}

void main() {
    srand(time(NULL));
    initializeCars();

    while (true) {
        printf("The traffic light is currently ");
        int light = rand() % 3;
        changeLight(light);

        printf("Cars on the road:\n");
        displayCars();

        if (light == GREEN_LIGHT) {
            printf("All cars are moving.\n");
        } else {
            printf("All cars are stopped.\n");
        }

        sleep(1);
    }
}