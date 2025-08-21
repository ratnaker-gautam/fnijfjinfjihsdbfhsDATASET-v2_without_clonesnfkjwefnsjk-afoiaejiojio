//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 100
#define CAR_COUNT 5
#define EMPTY '.'
#define CAR 'C'
#define DELAY 500000 // Microseconds

typedef struct {
    int position;
} Car;

Car cars[CAR_COUNT];

void initializeCars() {
    srand(time(NULL));
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
    }
}

void printRoad() {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate the string

    for (int i = 0; i < CAR_COUNT; i++) {
        road[cars[i].position] = CAR;
    }

    printf("%s\n", road);
}

void moveCars() {
    for (int i = 0; i < CAR_COUNT; i++) {
        int move = rand() % 3; // Random move: 0 (stay), 1 (forward), 2 (backward)
        if (move == 1 && cars[i].position < ROAD_LENGTH - 1) {
            cars[i].position++;
        } else if (move == 2 && cars[i].position > 0) {
            cars[i].position--;
        }
    }
}

void clearScreen() {
    // ANSI escape code to clear console
    printf("\033[H\033[J");
}

int main() {
    initializeCars();

    while (1) {
        clearScreen();
        printRoad();
        moveCars();
        usleep(DELAY); // Sleep for a short time
    }

    return 0;
}