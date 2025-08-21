//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int direction; // 0: north, 1: east, 2: south, 3: west
} Robot;

char map[MAP_WIDTH][MAP_HEIGHT];

void init_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = '.';
        }
    }
}

void print_map(Robot *robot) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (robot->position.x == i && robot->position.y == j) {
                printf("R");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

void move_robot(Robot *robot) {
    switch (robot->direction) {
        case 0: // north
            if (robot->position.y > 0) {
                robot->position.y--;
            }
            break;
        case 1: // east
            if (robot->position.x < MAP_WIDTH - 1) {
                robot->position.x++;
            }
            break;
        case 2: // south
            if (robot->position.y < MAP_HEIGHT - 1) {
                robot->position.y++;
            }
            break;
        case 3: // west
            if (robot->position.x > 0) {
                robot->position.x--;
            }
            break;
    }
}

void turn_robot(Robot *robot, int direction) {
    robot->direction = (robot->direction + direction + 4) % 4;
}

int main() {
    srand(time(NULL));

    // Initialize the map
    init_map();

    // Create the robot
    Robot robot;
    robot.position.x = rand() % MAP_WIDTH;
    robot.position.y = rand() % MAP_HEIGHT;
    robot.direction = rand() % 4;

    // Run the robot
    while (1) {
        // Print the map
        print_map(&robot);

        // Get the user input
        char input;
        scanf(" %c", &input);

        // Move the robot
        switch (input) {
            case 'w':
                move_robot(&robot);
                break;
            case 'a':
                turn_robot(&robot, -1);
                break;
            case 's':
                turn_robot(&robot, 1);
                break;
            case 'd':
                move_robot(&robot);
                break;
            case 'q':
                return 0;
        }
    }
}