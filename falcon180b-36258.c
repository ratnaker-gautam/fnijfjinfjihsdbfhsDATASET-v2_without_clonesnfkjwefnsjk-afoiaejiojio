//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NUM_ROBOTS 10
#define ROBOT_SPEED 5
#define ROBOT_RADIUS 3
#define ROBOT_INIT_POS_X (WIDTH / 2)
#define ROBOT_INIT_POS_Y (HEIGHT / 2)

int map[HEIGHT][WIDTH];
int robot_pos_x[NUM_ROBOTS], robot_pos_y[NUM_ROBOTS];
int robot_dir[NUM_ROBOTS];
int robot_speed[NUM_ROBOTS];

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }
}

void init_robots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robot_pos_x[i] = ROBOT_INIT_POS_X;
        robot_pos_y[i] = ROBOT_INIT_POS_Y;
        robot_dir[i] = rand() % 4;
        robot_speed[i] = ROBOT_SPEED;
    }
}

void move_robot(int id) {
    int new_x = robot_pos_x[id] + robot_speed[id] * cos(robot_dir[id]);
    int new_y = robot_pos_y[id] + robot_speed[id] * sin(robot_dir[id]);
    if (map[new_y][new_x] == 0) {
        robot_pos_x[id] = new_x;
        robot_pos_y[id] = new_y;
    } else {
        int angle = rand() % 360;
        robot_dir[id] = angle;
    }
}

void draw_robot(int id) {
    int x = robot_pos_x[id] - ROBOT_RADIUS;
    int y = robot_pos_y[id] - ROBOT_RADIUS;
    for (int i = 0; i < ROBOT_RADIUS * 2; i++) {
        for (int j = 0; j < ROBOT_RADIUS * 2; j++) {
            if ((i - ROBOT_RADIUS) * (i - ROBOT_RADIUS) + (j - ROBOT_RADIUS) * (j - ROBOT_RADIUS) <= ROBOT_RADIUS * ROBOT_RADIUS) {
                map[y + i][x + j] = 1;
            }
        }
    }
}

int main() {
    srand(time(0));
    init_map();
    init_robots();

    for (int i = 0; i < NUM_ROBOTS; i++) {
        draw_robot(i);
    }

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (map[i][j] == 1) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(i);
            draw_robot(i);
        }
    }

    return 0;
}