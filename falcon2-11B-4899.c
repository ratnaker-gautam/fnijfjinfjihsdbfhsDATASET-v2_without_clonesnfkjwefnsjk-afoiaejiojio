//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Car {
    int id;
    int speed;
    int position;
};

struct Car cars[100];

int main() {
    srand(time(0)); // seed the random number generator

    // initialize cars
    for (int i = 0; i < 100; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % 30 + 1; // 1-30
        cars[i].position = rand() % 1000; // random position on the road
    }

    // simulate traffic flow
    for (int i = 0; i < 100000; i++) {
        // calculate new position of each car based on its speed and time step
        for (int j = 0; j < 100; j++) {
            int newPosition = cars[j].position + cars[j].speed;
            if (newPosition >= 1000) { // car reaches end of the road
                newPosition = 0;
            }
            if (newPosition < 0) { // car reaches start of the road
                newPosition = 1000;
            }
            cars[j].position = newPosition;
        }

        // update the speed of each car based on their current position and the position of the car in front of them
        for (int j = 0; j < 100; j++) {
            if (j == 0) {
                cars[j].speed = 1; // first car is stationary
            } else {
                int distance = cars[j].position - cars[j-1].position;
                if (distance > 100) {
                    cars[j].speed = 1; // car is stuck in traffic
                } else if (distance < 5) {
                    cars[j].speed = 30; // car is moving freely
                } else {
                    cars[j].speed = distance / 5; // car is moving at a moderate speed
                }
            }
        }

        // print current state of the traffic
        for (int j = 0; j < 100; j++) {
            printf("Car %d is at position %d with speed %d\n", cars[j].id, cars[j].position, cars[j].speed);
        }
    }

    return 0;
}