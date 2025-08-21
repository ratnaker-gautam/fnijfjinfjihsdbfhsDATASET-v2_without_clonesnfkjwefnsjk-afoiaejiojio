//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 5
#define NUM_ROUNDS 3

typedef struct Car {
    char name[20];
    int speed;
    int position;
    int fuel;
} Car;

Car cars[NUM_CARS];

void initializeCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        strcpy(cars[i].name, "Car ");
        cars[i].speed = rand() % 5 + 1;
        cars[i].position = rand() % 100;
        cars[i].fuel = rand() % 100;
    }
}

void raceCars() {
    for (int i = 0; i < NUM_ROUNDS; i++) {
        for (int j = 0; j < NUM_CARS; j++) {
            moveCar(cars[j]);
        }
    }
}

void moveCar(Car *car) {
    int direction = rand() % 2;
    switch (direction) {
        case 0:
            car->position++;
            break;
        case 1:
            car->position--;
            break;
    }

    if (car->position > 100) {
        car->position = 0;
    } else if (car->position < 0) {
        car->position = 100;
    }

    car->fuel--;

    if (car->fuel <= 0) {
        printf("%s has run out of fuel and crashed!\n", car->name);
    }
}

int main() {
    initializeCars();
    raceCars();

    return 0;
}