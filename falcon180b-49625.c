//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 50
#define ROBOT_X_SPEED 10
#define ROBOT_Y_SPEED 10
#define ROBOT_RADIUS 5
#define OBSTACLE_RADIUS 10
#define NUM_OBSTACLES 20
#define MAX_MOVES 100

int robot_x, robot_y, robot_angle;
int num_obstacles, num_moves;

void init_obstacles() {
    srand(time(NULL));
    num_obstacles = rand() % (NUM_OBSTACLES + 1) + 1;
    int x, y;
    for (int i = 0; i < num_obstacles; i++) {
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (sqrt(pow(x - robot_x, 2) + pow(y - robot_y, 2)) < ROBOT_RADIUS + OBSTACLE_RADIUS);
        printf("Obstacle at (%d,%d)\n", x, y);
    }
}

void draw_obstacles() {
    for (int i = 0; i < num_obstacles; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        printf("X");
    }
}

void move_robot(int dx, int dy, int da) {
    robot_x += dx * ROBOT_X_SPEED;
    robot_y += dy * ROBOT_Y_SPEED;
    robot_angle += da * ROBOT_X_SPEED;
    if (robot_x < 0) {
        robot_x = WIDTH - 1;
    } else if (robot_x >= WIDTH) {
        robot_x = 0;
    }
    if (robot_y < 0) {
        robot_y = HEIGHT - 1;
    } else if (robot_y >= HEIGHT) {
        robot_y = 0;
    }
}

void check_collision() {
    for (int i = 0; i < num_obstacles; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (sqrt(pow(x - robot_x, 2) + pow(y - robot_y, 2)) < ROBOT_RADIUS + OBSTACLE_RADIUS) {
            printf("Collision detected!\n");
            exit(0);
        }
    }
}

int main() {
    init_obstacles();
    draw_obstacles();
    int moves = 0;
    while (moves < MAX_MOVES) {
        int dx, dy, da;
        printf("Enter move (dx dy da): ");
        scanf("%d %d %d", &dx, &dy, &da);
        move_robot(dx, dy, da);
        check_collision();
        moves++;
    }
    printf("Robot reached destination without collision.\n");
    return 0;
}