//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_house(char house[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", house[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char house[ROWS][COLS];

    // Initialize house with walls
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            house[i][j] = '#';
        }
    }

    // Place doors and windows randomly
    for (int i = 0; i < 5; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        while (house[r][c]!= '#') {
            r = rand() % ROWS;
            c = rand() % COLS;
        }
        house[r][c] = 'D';
    }

    for (int i = 0; i < 10; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        while (house[r][c]!= '#') {
            r = rand() % ROWS;
            c = rand() % COLS;
        }
        house[r][c] = 'W';
    }

    // Draw the house
    draw_house(house);

    return 0;
}