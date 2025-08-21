//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    char name[50];
} Robot;

void initialize_robot(Robot *robot, const char *name, int start_x, int start_y) {
    robot->position.x = start_x;
    robot->position.y = start_y;
    snprintf(robot->name, sizeof(robot->name), "%s", name);
}

void print_status(Robot *robot) {
    printf("Robot %s is at position (%d, %d)\n", robot->name, robot->position.x, robot->position.y);
}

int move_robot(Robot *robot, int direction) {
    switch (direction) {
        case 0: // Move up
            if (robot->position.y < MAX_Y - 1) {
                robot->position.y++;
                return 1;
            }
            break;
        case 1: // Move down
            if (robot->position.y > 0) {
                robot->position.y--;
                return 1;
            }
            break;
        case 2: // Move left
            if (robot->position.x > 0) {
                robot->position.x--;
                return 1;
            }
            break;
        case 3: // Move right
            if (robot->position.x < MAX_X - 1) {
                robot->position.x++;
                return 1;
            }
            break;
    }
    return 0; // Invalid move
}

void random_movement(Robot *robot, int steps) {
    srand(time(NULL)); // Seed for randomness
    for (int i = 0; i < steps; i++) {
        int direction = rand() % 4; // Random direction

        if (move_robot(robot, direction)) {
            print_status(robot);
        } else {
            printf("Robot %s attempted an invalid move!\n", robot->name);
        }
        usleep(500000); // Sleep for half a second to simulate movement delay
    }
}

void load_obstacles(int obstacles[][2], int num_obstacles) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < num_obstacles; i++) {
        obstacles[i][0] = rand() % MAX_X; // X coordinate
        obstacles[i][1] = rand() % MAX_Y; // Y coordinate
    }
}

int check_collision(Robot *robot, int obstacles[][2], int num_obstacles) {
    for (int i = 0; i < num_obstacles; i++) {
        if (robot->position.x == obstacles[i][0] && robot->position.y == obstacles[i][1]) {
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}

int main() {
    Robot scavenger;
    initialize_robot(&scavenger, "Scavenger", 50, 50);
    
    printf("In a world overrun by mutants and the remnants of advanced tech, your trusty bot awakens...\n");
    sleep(2);
    
    print_status(&scavenger);
    int num_obstacles = 10;
    int obstacles[10][2];

    load_obstacles(obstacles, num_obstacles);
    
    for (int i = 0; i < 10; i++) {
        random_movement(&scavenger, 5);

        // Check collision with obstacles
        if (check_collision(&scavenger, obstacles, num_obstacles)) {
            printf("Warning! Robot %s has collided with an obstacle at (%d, %d).\n", scavenger.name, scavenger.position.x, scavenger.position.y);
            break; // End simulation on collision
        }
    }

    printf("Mission ended, the robotic survivor will now enter sleep mode.\n");
    return 0;
}