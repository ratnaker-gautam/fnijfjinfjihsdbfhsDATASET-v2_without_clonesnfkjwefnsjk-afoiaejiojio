//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROBOTS 5
#define NUM_ROBOTS_X 3
#define NUM_ROBOTS_Y 2
#define ROBOT_SPEED 2
#define ROBOT_SIZE 3

int robot_x[NUM_ROBOTS];
int robot_y[NUM_ROBOTS];
int robot_direction[NUM_ROBOTS];
int robot_speed[NUM_ROBOTS];

void initialize_robots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robot_x[i] = (i % NUM_ROBOTS_X) * ROBOT_SIZE;
        robot_y[i] = (i / NUM_ROBOTS_Y) * ROBOT_SIZE;
        robot_direction[i] = 1;
        robot_speed[i] = ROBOT_SPEED;
    }
}

void draw_robot(int x, int y, int size, char symbol) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (x + i >= 0 && x + i < 80 && y + j >= 0 && y + j < 24) {
                printf("%c", symbol);
            }
        }
    }
}

void move_robots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        if (robot_direction[i] == 1) {
            robot_x[i] += robot_speed[i];
        } else {
            robot_x[i] -= robot_speed[i];
        }
        if (robot_x[i] < 0 || robot_x[i] >= 80) {
            robot_direction[i] = -robot_direction[i];
        }
        if (robot_y[i] == 0 || robot_y[i] == 23) {
            robot_speed[i] = -robot_speed[i];
        }
        draw_robot(robot_x[i], robot_y[i], ROBOT_SIZE, '*');
    }
}

int main() {
    initialize_robots();
    while (1) {
        system("clear");
        move_robots();
        printf("\nPress any key to continue...");
        getchar();
    }
    return 0;
}