//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

void move_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
            case 2:
                cars[i].position++;
                break;
            case 3:
                cars[i].position--;
                break;
        }
    }
}

int main() {
    Car cars[MAX_CARS];
    int num_cars = 0;

    // Initialize the traffic light
    int traffic_light = 0;

    // Create a loop to simulate traffic flow
    while (1) {
        // Create a new car if the queue is not full
        if (num_cars < MAX_CARS) {
            cars[num_cars].position = 0;
            cars[num_cars].direction = rand() % 4;
            cars[num_cars].speed = rand() % 10 + 1;
            num_cars++;
        }

        // Move the cars
        move_cars(cars, num_cars);

        // Update the traffic light
        traffic_light = (traffic_light + 1) % 3;

        // Print the traffic flow
        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: position %d, direction %d, speed %d\n", i + 1, cars[i].position, cars[i].direction, cars[i].speed);
        }

        // Pause for a while
        sleep(1);
    }

    return 0;
}