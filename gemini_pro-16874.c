//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot struct
typedef struct robot {
    int x;
    int y;
    int direction;  // 0: up, 1: right, 2: down, 3: left
} robot;

// Initialize robot
void init_robot(robot *r) {
    r->x = 0;
    r->y = 0;
    r->direction = 0;
}

// Move robot forward
void move_forward(robot *r) {
    switch (r->direction) {
        case 0:
            r->y--;
            break;
        case 1:
            r->x++;
            break;
        case 2:
            r->y++;
            break;
        case 3:
            r->x--;
            break;
    }
}

// Turn robot left
void turn_left(robot *r) {
    r->direction = (r->direction + 3) % 4;
}

// Turn robot right
void turn_right(robot *r) {
    r->direction = (r->direction + 1) % 4;
}

// Get robot's coordinates
void get_coordinates(robot *r, int *x, int *y) {
    *x = r->x;
    *y = r->y;
}

// Main program
int main() {
    // Initialize robot
    robot r;
    init_robot(&r);

    // Generate random sequence of moves
    srand(time(NULL));
    int num_moves = rand() % 100;
    int moves[num_moves];
    for (int i = 0; i < num_moves; i++) {
        moves[i] = rand() % 4;
    }

    // Execute moves
    for (int i = 0; i < num_moves; i++) {
        switch (moves[i]) {
            case 0:
                move_forward(&r);
                break;
            case 1:
                turn_left(&r);
                break;
            case 2:
                turn_right(&r);
                break;
        }
    }

    // Get robot's coordinates
    int x, y;
    get_coordinates(&r, &x, &y);

    // Print robot's coordinates
    printf("Robot's coordinates: (%d, %d)\n", x, y);

    return 0;
}