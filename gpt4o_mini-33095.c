//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define MAX_QUEUE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position path[MAX_QUEUE];
    int front;
    int rear;
} Queue;

Queue movementQueue;
Position robotPosition = {0, 0};
int running = 1;

void initializeQueue() {
    movementQueue.front = -1;
    movementQueue.rear = -1;
}

int isQueueEmpty() {
    return (movementQueue.front == -1);
}

int isQueueFull() {
    return (movementQueue.rear + 1) % MAX_QUEUE == movementQueue.front;
}

void enqueue(Position pos) {
    if (isQueueFull()) {
        printf("Movement queue is full!\n");
        return;
    }
    if (isQueueEmpty()) {
        movementQueue.front = 0;
    }
    movementQueue.rear = (movementQueue.rear + 1) % MAX_QUEUE;
    movementQueue.path[movementQueue.rear] = pos;
}

Position dequeue() {
    Position pos = {0, 0};
    if (isQueueEmpty()) {
        printf("Movement queue is empty!\n");
        return pos;
    }
    pos = movementQueue.path[movementQueue.front];
    if (movementQueue.front == movementQueue.rear) {
        movementQueue.front = -1;
        movementQueue.rear = -1;
    } else {
        movementQueue.front = (movementQueue.front + 1) % MAX_QUEUE;
    }
    return pos;
}

void sigint_handler(int sig) {
    running = 0;
    printf("\nStopping the robot gracefully...\n");
}

void moveRobot(int x, int y) {
    robotPosition.x += x;
    robotPosition.y += y;
    printf("Robot moved to position (%d, %d)\n", robotPosition.x, robotPosition.y);
}

void processMovements() {
    while (running) {
        if (!isQueueEmpty()) {
            Position nextMove = dequeue();
            moveRobot(nextMove.x, nextMove.y);
        } else {
            usleep(500000); // Sleep for half a second
        }
    }
}

int main() {
    signal(SIGINT, sigint_handler);
    initializeQueue();

    // Add movements to queue
    Position moves[] = {
        {1, 0},   // Move right
        {0, 1},   // Move up
        {-1, 0},  // Move left
        {0, -1},  // Move down
        {2, 1},   // Move right up
        {1, 1},   // Move diagonal up right
        {-2, -1}, // Move left down
        {0, 0}    // Move nowhere
    };

    int numMoves = sizeof(moves) / sizeof(moves[0]);
    for (int i = 0; i < numMoves; i++) {
        enqueue(moves[i]);
    }

    printf("Starting the robot movement...\n");
    processMovements();

    printf("Final position of the robot: (%d, %d)\n", robotPosition.x, robotPosition.y);
    return 0;
}