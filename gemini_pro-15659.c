//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROBOT_NUM 5
#define MOVEMENT_NUM 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int movement;
} Robot;

Robot robots[ROBOT_NUM];

void init_robots() {
    for (int i = 0; i < ROBOT_NUM; i++) {
        robots[i].position.x = rand() % 100;
        robots[i].position.y = rand() % 100;
        robots[i].movement = rand() % MOVEMENT_NUM;
    }
}

void move_robots() {
    for (int i = 0; i < ROBOT_NUM; i++) {
        switch (robots[i].movement) {
            case 0:
                robots[i].position.x++;
                break;
            case 1:
                robots[i].position.x--;
                break;
            case 2:
                robots[i].position.y++;
                break;
            case 3:
                robots[i].position.y--;
                break;
            case 4:
                robots[i].position.x++;
                robots[i].position.y++;
                break;
            case 5:
                robots[i].position.x--;
                robots[i].position.y++;
                break;
            case 6:
                robots[i].position.x++;
                robots[i].position.y--;
                break;
            case 7:
                robots[i].position.x--;
                robots[i].position.y--;
                break;
            case 8:
                robots[i].movement = (robots[i].movement + 1) % MOVEMENT_NUM;
                break;
            case 9:
                robots[i].movement = (robots[i].movement - 1 + MOVEMENT_NUM) % MOVEMENT_NUM;
                break;
        }
    }
}

void print_robots() {
    for (int i = 0; i < ROBOT_NUM; i++) {
        printf("Robot %d: (%d, %d)\n", i, robots[i].position.x, robots[i].position.y);
    }
}

int main() {
    srand(time(NULL));

    init_robots();

    for (int i = 0; i < 100; i++) {
        move_robots();
        print_robots();
        printf("\n");
    }

    return 0;
}