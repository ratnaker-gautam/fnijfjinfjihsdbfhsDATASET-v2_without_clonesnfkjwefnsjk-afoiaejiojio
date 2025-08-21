//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_SPEED 5

typedef struct Car {
    int lane;
    int speed;
    int position;
    struct Car* next;
} Car;

Car* createCar() {
    Car* car = malloc(sizeof(Car));
    car->lane = rand() % NUM_LANE;
    car->speed = rand() % MAX_SPEED;
    car->position = rand() % 1000;
    car->next = NULL;
    return car;
}

void simulateTrafficFlow(Car* head) {
    time_t tStart = time(NULL);
    time_t tEnd = tStart + 10; // Simulate for 10 seconds

    while (time(NULL) < tEnd) {
        // Move each car forward
        Car* currentCar = head;
        while (currentCar) {
            currentCar->position++;
            if (currentCar->position % 1000 == 0) {
                // Car reaches the end of the road, so it changes lanes and speeds up
                currentCar->lane = (currentCar->lane + 1) % NUM_LANE;
                currentCar->speed = (currentCar->speed + 1) % MAX_SPEED;
            }
            currentCar = currentCar->next;
        }

        // Print the traffic flow
        printf("Time: %.2f seconds\n", (double)time(NULL) - tStart);
        printf("Lane 0: ");
        printCars(head, 0);
        printf("Lane 1: ");
        printCars(head, 1);
        printf("Lane 2: ");
        printCars(head, 2);
        printf("\n");
    }

    // Free the memory used by the cars
    freeCars(head);
}

void printCars(Car* head, int lane) {
    Car* currentCar = head;
    while (currentCar) {
        if (currentCar->lane == lane) {
            printf("%d ", currentCar->position);
        }
        currentCar = currentCar->next;
    }
}

void freeCars(Car* head) {
    Car* currentCar = head;
    Car* nextCar = NULL;

    while (currentCar) {
        nextCar = currentCar->next;
        free(currentCar);
        currentCar = nextCar;
    }
}

int main() {
    // Create a linked list of cars
    Car* head = createCar();
    head->next = createCar();
    head->next->next = createCar();

    // Simulate traffic flow
    simulateTrafficFlow(head);

    return 0;
}