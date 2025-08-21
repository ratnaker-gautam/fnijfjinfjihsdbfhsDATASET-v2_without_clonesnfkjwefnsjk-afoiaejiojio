//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DELAY 100

void draw_traffic(int traffic_lights[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (traffic_lights[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    int traffic_lights[ROWS][COLS];

    // Initialize traffic lights to green
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            traffic_lights[i][j] = 1;
        }
    }

    int current_row = 0;
    int current_col = 0;

    while (1) {
        draw_traffic(traffic_lights);

        // Change traffic lights
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (i == current_row && j == current_col) {
                    traffic_lights[i][j] = 1;
                } else if (traffic_lights[i][j] == 1) {
                    traffic_lights[i][j] = 0;
                } else {
                    traffic_lights[i][j] = 1;
                }
            }
        }

        // Move current position
        current_row = (current_row + 1) % ROWS;
        current_col = (current_col + 1) % COLS;

        sleep(DELAY);
    }

    return 0;
}