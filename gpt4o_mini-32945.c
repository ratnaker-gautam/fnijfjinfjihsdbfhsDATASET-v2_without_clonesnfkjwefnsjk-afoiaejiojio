//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define ITERATIONS 50

// The tapestry of existence
char universe[HEIGHT][WIDTH];

// Function to clear the canvas of dreams
void clear_universe() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            universe[i][j] = ' ';
        }
    }
}

// Function to display the cosmic fabric of life
void display_universe() {
    system("clear"); // Clear the earthly distraction
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", universe[i][j]);
        }
        printf("\n");
    }
}

// The pulse of existence: neighbor count
int count_neighbors(int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if ((dx == 0 && dy == 0) || x + dx < 0 || x + dx >= HEIGHT || y + dy < 0 || y + dy >= WIDTH) {
                continue; // Skip the self and boundaries
            }
            if (universe[x + dx][y + dy] == '*') {
                count++;
            }
        }
    }
    return count;
}

// The symphony of life: update the universe
void update_universe() {
    char new_universe[HEIGHT][WIDTH];
    memcpy(new_universe, universe, sizeof(universe));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);

            // Birth, life, and death woven together
            if (universe[i][j] == '*' && (neighbors < 2 || neighbors > 3)) {
                new_universe[i][j] = ' '; // A dream fades into oblivion
            } else if (universe[i][j] == ' ' && neighbors == 3) {
                new_universe[i][j] = '*'; // A new dream is born
            }
        }
    }
    memcpy(universe, new_universe, sizeof(new_universe));
}

// The favored seeds of dreams
void init_universe() {
    clear_universe();
    universe[1][1] = '*';
    universe[1][2] = '*';
    universe[2][1] = '*';
    universe[5][7] = '*'; // A fleeting spark
    universe[5][8] = '*'; // A whisper in the void
    universe[6][7] = '*'; // A breath of life
}

// The surrealist protector of dreams
int main() {
    srand(time(NULL)); // Invoke the randomness of time

    init_universe(); // We plant the seeds
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        display_universe(); // Witness the fluttering fabric of existence
        update_universe(); // Move forward, never backward
        usleep(300000); // Pause for the viewer’s gasp
    }

    printf("The dreams have been lived...\n");
    return 0;
}