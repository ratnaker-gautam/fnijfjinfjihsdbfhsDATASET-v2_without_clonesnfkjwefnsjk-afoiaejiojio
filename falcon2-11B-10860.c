//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void traffic_flow_simulation() {
    int num_cars = 100;
    int num_lanes = 3;
    int num_steps = 600;
    int cars[num_cars][3];

    srand(time(NULL));

    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < num_lanes; j++) {
            cars[i][j] = rand() % 5 + 1;
        }
    }

    for (int step = 0; step < num_steps; step++) {
        int lanes[num_lanes];

        for (int i = 0; i < num_cars; i++) {
            for (int j = 0; j < num_lanes; j++) {
                if (cars[i][j] == 1) {
                    cars[i][j] = 2;
                    cars[i][(j + 1) % num_lanes] = 1;
                    lanes[j]++;
                } else if (cars[i][j] == 2) {
                    cars[i][j] = 3;
                    cars[i][(j + 1) % num_lanes] = 2;
                    lanes[j]--;
                } else if (cars[i][j] == 3) {
                    cars[i][j] = 1;
                    cars[i][(j + 1) % num_lanes] = 3;
                    lanes[j]--;
                }
            }
        }

        for (int i = 0; i < num_lanes; i++) {
            if (lanes[i] == 0) {
                for (int j = 0; j < num_cars; j++) {
                    cars[j][i] = 0;
                }
            }
        }

        printf("%d ", step);
    }

    printf("\n");
}

int main() {
    traffic_flow_simulation();
    return 0;
}