//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_TARGETS 5
#define N_SATELLITES 3

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point location;
    int signal_strength;
} Satellite;

typedef struct {
    Point location;
    int distance;
} Target;

void generate_satellites(Satellite satellites[N_SATELLITES]) {
    for (int i = 0; i < N_SATELLITES; i++) {
        satellites[i].location.x = rand() % 100;
        satellites[i].location.y = rand() % 100;
        satellites[i].signal_strength = rand() % 100;
    }
}

void generate_targets(Target targets[N_TARGETS]) {
    for (int i = 0; i < N_TARGETS; i++) {
        targets[i].location.x = rand() % 100;
        targets[i].location.y = rand() % 100;
        targets[i].distance = rand() % 100;
    }
}

void calculate_position(Satellite satellites[N_SATELLITES], Target targets[N_TARGETS]) {
    for (int i = 0; i < N_SATELLITES; i++) {
        for (int j = 0; j < N_TARGETS; j++) {
            double distance = sqrt(pow(satellites[i].location.x - targets[j].location.x, 2) + pow(satellites[i].location.y - targets[j].location.y, 2));
            if (distance < targets[j].distance) {
                targets[j].distance = distance;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Satellite satellites[N_SATELLITES];
    Target targets[N_TARGETS];

    generate_satellites(satellites);
    generate_targets(targets);

    calculate_position(satellites, targets);

    for (int i = 0; i < N_TARGETS; i++) {
        printf("Target %d is %d units away\n", i, targets[i].distance);
    }

    return 0;
}