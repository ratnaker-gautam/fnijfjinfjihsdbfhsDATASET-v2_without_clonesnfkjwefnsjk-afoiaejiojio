//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100
#define MAX_SHAPES 10

typedef struct {
    int x;
    int y;
    int shape;
} Robot;

Robot robot;

void init_robot() {
    robot.x = 0;
    robot.y = 0;
    robot.shape = 0;
}

void move_robot(int direction) {
    switch (direction) {
        case 0:
            robot.y--;
            break;
        case 1:
            robot.x++;
            break;
        case 2:
            robot.y++;
            break;
        case 3:
            robot.x--;
            break;
    }
}

void change_shape(int shape) {
    robot.shape = shape;
}

void print_robot() {
    printf("Robot is at (%d, %d) in shape %d\n", robot.x, robot.y, robot.shape);
}

int main() {
    srand(time(NULL));

    init_robot();

    for (int i = 0; i < 100; i++) {
        int direction = rand() % 4;
        int shape = rand() % MAX_SHAPES;

        move_robot(direction);
        change_shape(shape);

        print_robot();
    }

    return 0;
}