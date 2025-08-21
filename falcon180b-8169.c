//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 20
#define ROW_SIZE 4
#define COL_SIZE 5
#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

// Function to generate random traffic
void generate_traffic(int traffic_lights[MAX_ROWS][MAX_COLS], int row, int col) {
    int count = 0;
    int direction = rand() % 2; // 0 for north-south, 1 for east-west
    while (count < 10) {
        int x = row + direction;
        int y = col + rand() % 3 - 1;
        if (x >= 0 && x < MAX_ROWS && y >= 0 && y < MAX_COLS) {
            traffic_lights[x][y] = 1;
            count++;
        }
    }
}

// Function to update traffic lights
void update_traffic_lights(int traffic_lights[MAX_ROWS][MAX_COLS], int row, int col, int light_duration) {
    int count = 0;
    while (count < light_duration) {
        printf("\r");
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                if (traffic_lights[i][j] == 1) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
        fflush(stdout);
        count++;
        usleep(100000);
    }
}

// Main function
int main() {
    srand(time(NULL));
    int traffic_lights[MAX_ROWS][MAX_COLS] = {0};
    int row = 0;
    int col = 0;

    // Initialize traffic lights
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            traffic_lights[i][j] = 0;
        }
    }

    // Generate traffic
    generate_traffic(traffic_lights, row, col);

    // Update traffic lights
    update_traffic_lights(traffic_lights, row, col, RED_LIGHT_DURATION);
    update_traffic_lights(traffic_lights, row, col, YELLOW_LIGHT_DURATION);
    update_traffic_lights(traffic_lights, row, col, GREEN_LIGHT_DURATION);

    return 0;
}