//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: secure
// Game of Life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_STEPS 1000

// Cell state
#define DEAD 0
#define ALIVE 1

// Neighbor count
#define NEIGHBOR_COUNT 8

// Rules
#define RULE_1 2 // Birth
#define RULE_2 3 // Survival
#define RULE_3 3 // Overpopulation
#define RULE_4 3 // Underpopulation

// Neighbor offsets
int neighbor_offsets[NEIGHBOR_COUNT][2] = {
    { -1, -1 }, { 0, -1 }, { 1, -1 },
    { -1, 0 }, { 1, 0 },
    { -1, 1 }, { 0, 1 }, { 1, 1 }
};

// Cell data
int cell_data[HEIGHT][WIDTH];

// Print cell data
void print_cell_data() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (cell_data[i][j] == ALIVE) {
                printf("x");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Update cell state
void update_cell_state() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbor_count = 0;
            for (int k = 0; k < NEIGHBOR_COUNT; k++) {
                int x = i + neighbor_offsets[k][0];
                int y = j + neighbor_offsets[k][1];
                if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
                    neighbor_count += cell_data[x][y];
                }
            }
            if (cell_data[i][j] == ALIVE) {
                if (neighbor_count < RULE_1 || neighbor_count > RULE_2) {
                    cell_data[i][j] = DEAD;
                }
            } else {
                if (neighbor_count == RULE_3) {
                    cell_data[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    // Initialize cell data
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            cell_data[i][j] = DEAD;
        }
    }

    // Set initial conditions
    cell_data[HEIGHT / 2][WIDTH / 2] = ALIVE;

    // Print initial state
    print_cell_data();

    // Update state
    for (int i = 0; i < MAX_STEPS; i++) {
        update_cell_state();
        print_cell_data();
    }

    return 0;
}