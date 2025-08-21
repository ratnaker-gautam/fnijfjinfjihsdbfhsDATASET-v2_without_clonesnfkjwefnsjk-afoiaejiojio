//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 10

int map[ROWS][COLS];
int cars[ROWS][COLS];

void initialize() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = 0;
            cars[i][j] = 0;
        }
    }
}

void generate_traffic() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
                map[i][j] = 1;
            } else {
                map[i][j] = rand() % 2;
            }
        }
    }
}

void display_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void move_cars() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 0) {
                if (cars[i][j] == 0) {
                    cars[i][j] = 1;
                }
            } else {
                if (cars[i][j] == 1) {
                    if (j < COLS - 1 && map[i][j + 1] == 0) {
                        cars[i][j] = 0;
                        cars[i][j + 1] = 1;
                    } else if (i < ROWS - 1 && map[i + 1][j] == 0) {
                        cars[i][j] = 0;
                        cars[i + 1][j] = 1;
                    }
                }
            }
        }
    }
}

int main() {
    initialize();
    generate_traffic();

    while (1) {
        display_map();
        move_cars();
        printf("\nPress any key to continue or q to quit\n");
        char c = getchar();
        if (c == 'q' || c == 27) {
            break;
        }
    }

    return 0;
}