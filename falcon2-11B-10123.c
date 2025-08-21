//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int speed;
    int lane;
    int direction;
} Car;

typedef struct {
    int front;
    int rear;
    Car cars[4];
} Highway;

int main() {
    Highway highway;
    int numLanes = 4;
    int numCars = 50;

    highway.front = 0;
    highway.rear = 0;

    srand(time(NULL));

    // Generate car speeds and directions
    for (int i = 0; i < numCars; i++) {
        int speed = rand() % 100 + 1;
        int direction = rand() % 2 == 0? 1 : -1;
        Car car;
        car.speed = speed;
        car.lane = rand() % numLanes;
        car.direction = direction;
        highway.cars[car.lane] = car;
    }

    // Simulate traffic flow
    while (highway.rear < numCars) {
        int currentLane = -1;
        int nextLane = -1;

        // Move cars forward
        for (int i = 0; i < numLanes; i++) {
            if (highway.cars[i].direction == 1 && (currentLane == -1 || highway.cars[i].speed > highway.cars[currentLane].speed)) {
                currentLane = i;
            } else if (highway.cars[i].direction == -1 && (nextLane == -1 || highway.cars[i].speed > highway.cars[nextLane].speed)) {
                nextLane = i;
            }
        }

        // Move cars backward
        for (int i = numLanes - 1; i >= 0; i--) {
            if (highway.cars[i].direction == 1 && (currentLane == -1 || highway.cars[i].speed > highway.cars[currentLane].speed)) {
                currentLane = i;
            } else if (highway.cars[i].direction == -1 && (nextLane == -1 || highway.cars[i].speed > highway.cars[nextLane].speed)) {
                nextLane = i;
            }
        }

        // Move cars to the next lane
        if (currentLane!= nextLane) {
            if (currentLane == -1) {
                currentLane = 0;
            } else if (nextLane == -1) {
                nextLane = numLanes - 1;
            } else {
                currentLane++;
                nextLane--;
            }
            if (currentLane < 0 || currentLane >= numLanes || nextLane < 0 || nextLane >= numLanes) {
                continue;
            }
            Car tempCar = highway.cars[currentLane];
            highway.cars[currentLane] = highway.cars[nextLane];
            highway.cars[nextLane] = tempCar;
        }

        // Move cars to the next lane in the opposite direction
        if (currentLane!= -1 && nextLane!= -1) {
            if (currentLane == 0 && nextLane == numLanes - 1) {
                continue;
            }
            Car tempCar = highway.cars[currentLane];
            highway.cars[currentLane] = highway.cars[nextLane];
            highway.cars[nextLane] = tempCar;
        }

        // Move cars to the previous lane
        if (currentLane!= numLanes - 1) {
            if (currentLane == -1) {
                currentLane = 0;
            } else if (nextLane == numLanes - 1) {
                nextLane = -1;
            } else {
                currentLane--;
                nextLane++;
            }
            if (currentLane < 0 || currentLane >= numLanes || nextLane < 0 || nextLane >= numLanes) {
                continue;
            }
            Car tempCar = highway.cars[currentLane];
            highway.cars[currentLane] = highway.cars[nextLane];
            highway.cars[nextLane] = tempCar;
        }

        // Move cars to the previous lane in the opposite direction
        if (currentLane!= numLanes - 1 && nextLane!= numLanes - 1) {
            if (currentLane == 0 && nextLane == numLanes - 2) {
                continue;
            }
            Car tempCar = highway.cars[currentLane];
            highway.cars[currentLane] = highway.cars[nextLane];
            highway.cars[nextLane] = tempCar;
        }

        // Update rear car
        if (currentLane!= -1 && nextLane!= -1) {
            highway.rear = currentLane;
        } else if (currentLane == -1) {
            highway.rear = numLanes - 1;
        } else if (nextLane == -1) {
            highway.rear = currentLane - 1;
        }
    }

    printf("Cars at the end of the highway: ");
    for (int i = 0; i < numLanes; i++) {
        printf("%d, ", highway.cars[i].speed);
    }
    printf("\n");

    return 0;
}