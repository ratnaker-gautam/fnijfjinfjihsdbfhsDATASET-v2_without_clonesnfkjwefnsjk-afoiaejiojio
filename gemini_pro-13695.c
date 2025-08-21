//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int floor;
    int up;
    int down;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].up = 0;
        elevators[i].down = 0;
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].up > 0) {
            elevators[i].floor++;
            elevators[i].up--;
        } else if (elevators[i].down > 0) {
            elevators[i].floor--;
            elevators[i].down--;
        }
    }
}

void print_elevators() {
    printf("Elevators:\n");
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d:\n", i);
        printf("  Floor: %d\n", elevators[i].floor);
        printf("  Up: %d\n", elevators[i].up);
        printf("  Down: %d\n", elevators[i].down);
    }
}

int main() {
    srand(time(NULL));

    init_elevators();

    for (int i = 0; i < 100; i++) {
        // Randomly generate requests
        for (int j = 0; j < NUM_FLOORS; j++) {
            if (rand() % 2 == 0) {
                elevators[rand() % NUM_ELEVATORS].up++;
            } else {
                elevators[rand() % NUM_ELEVATORS].down++;
            }
        }

        // Move the elevators
        move_elevators();

        // Print the elevator status
        print_elevators();
    }

    return 0;
}