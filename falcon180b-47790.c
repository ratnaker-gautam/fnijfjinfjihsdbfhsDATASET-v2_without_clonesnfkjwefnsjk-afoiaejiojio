//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define NUM_ROBOTS 10
#define MOVE_DISTANCE 10

int robots[NUM_ROBOTS][2] = {{0, 0}};

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i][0] = rand() % SIZE;
        robots[i][1] = rand() % SIZE;
    }
}

void moveRobots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (dx == 0 && dy == 0) {
            continue;
        }
        int newX = robots[i][0] + dx * MOVE_DISTANCE;
        int newY = robots[i][1] + dy * MOVE_DISTANCE;
        if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE) {
            robots[i][0] = newX;
            robots[i][1] = newY;
        }
    }
}

void printRobots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        printf("Robot %d is at (%d,%d)\n", i+1, robots[i][0], robots[i][1]);
    }
}

int main() {
    initialize();
    while (1) {
        system("clear");
        printRobots();
        moveRobots();
        sleep(1);
    }
    return 0;
}