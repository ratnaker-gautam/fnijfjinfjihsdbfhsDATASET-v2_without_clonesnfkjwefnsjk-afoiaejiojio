//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the structure for a car
struct Car {
    int speed;
    int lane;
    int time;
};

// Define the structure for a queue
struct Queue {
    struct Car cars[100];
    int front;
    int rear;
};

// Function to initialize the queue
void initQueue(struct Queue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

// Function to insert a car into the queue
void enqueue(struct Queue *queue, struct Car car) {
    if (queue->rear == 100) {
        printf("Queue is full, cannot insert car.\n");
        return;
    }
    queue->cars[++queue->rear] = car;
}

// Function to remove a car from the queue
struct Car dequeue(struct Queue *queue) {
    if (queue->front == -1) {
        printf("Queue is empty, cannot remove car.\n");
        return (struct Car){0};
    }
    struct Car car = queue->cars[queue->front];
    queue->front = (queue->front + 1) % 100;
    return car;
}

// Function to display the current state of the queue
void displayQueue(struct Queue *queue) {
    int i;
    printf("Front: %d\n", queue->front);
    printf("Rear: %d\n", queue->rear);
    printf("Cars in queue:\n");
    for (i = 0; i < 100; i++) {
        printf("Car %d: speed = %d, lane = %d, time = %d\n", i + 1, queue->cars[i].speed, queue->cars[i].lane, queue->cars[i].time);
    }
}

int main() {
    struct Queue queue;
    initQueue(&queue);

    // Insert cars into the queue
    struct Car car1 = (struct Car){5, 1, 0};
    enqueue(&queue, car1);
    struct Car car2 = (struct Car){3, 2, 0};
    enqueue(&queue, car2);
    struct Car car3 = (struct Car){8, 1, 0};
    enqueue(&queue, car3);

    // Display the initial state of the queue
    displayQueue(&queue);

    // Process the cars in the queue
    struct Car car = dequeue(&queue);
    while (car.speed!= 0) {
        car.time++;
        if (car.lane == 1) {
            car.speed = 4;
            enqueue(&queue, car);
        } else if (car.lane == 2) {
            car.speed = 3;
            enqueue(&queue, car);
        } else if (car.lane == 3) {
            car.speed = 2;
            enqueue(&queue, car);
        } else if (car.lane == 4) {
            car.speed = 1;
            enqueue(&queue, car);
        }
        car = dequeue(&queue);
    }

    // Display the final state of the queue
    displayQueue(&queue);

    return 0;
}