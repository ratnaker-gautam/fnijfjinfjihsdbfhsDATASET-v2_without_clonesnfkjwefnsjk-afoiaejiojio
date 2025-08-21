//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 10
#define FIELD_WIDTH 100
#define FIELD_HEIGHT 100

typedef struct {
    int x, y;
    int speed;
    int direction;
} Robot;

void init_field(int field[FIELD_HEIGHT][FIELD_WIDTH]) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_WIDTH; j++) {
            field[i][j] = 0;
        }
    }
}

void draw_field(int field[FIELD_HEIGHT][FIELD_WIDTH]) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_WIDTH; j++) {
            if (field[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_robot(Robot *robot, int field[FIELD_HEIGHT][FIELD_WIDTH]) {
    int new_x = robot->x + robot->speed * robot->direction;
    int new_y = robot->y;

    if (new_x >= 0 && new_x < FIELD_WIDTH && new_y >= 0 && new_y < FIELD_HEIGHT) {
        if (field[new_y][new_x] == 0) {
            robot->x = new_x;
            robot->y = new_y;
        } else {
            robot->direction = (robot->direction + 1) % 4;
        }
    } else {
        robot->direction = (robot->direction + 1) % 4;
    }
}

int main() {
    srand(time(NULL));

    int field[FIELD_HEIGHT][FIELD_WIDTH];
    init_field(field);

    Robot robots[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % FIELD_WIDTH;
        robots[i].y = rand() % FIELD_HEIGHT;
        robots[i].speed = rand() % 5 + 1;
        robots[i].direction = rand() % 4;
    }

    while (1) {
        system("clear");
        draw_field(field);

        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(&robots[i], field);
            field[robots[i].y][robots[i].x] = 1;
        }

        usleep(100000);
    }

    return 0;
}