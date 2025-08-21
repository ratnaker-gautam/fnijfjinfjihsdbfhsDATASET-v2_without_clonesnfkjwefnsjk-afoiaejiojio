//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_OBSTACLES 10
#define WORLD_SIZE 20

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position obstacles[MAX_OBSTACLES];
    int obstacle_count;
    Position robot;
} Environment;

void initialize_environment(Environment *env) {
    env->robot.x = WORLD_SIZE / 2;
    env->robot.y = WORLD_SIZE / 2;
    env->obstacle_count = 0;

    // Place random obstacles in the environment
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        env->obstacles[i].x = rand() % WORLD_SIZE;
        env->obstacles[i].y = rand() % WORLD_SIZE;

        // Check if the obstacle is on the robot's position
        if (env->obstacles[i].x == env->robot.x && env->obstacles[i].y == env->robot.y) {
            i--;  // Retry placing this obstacle
        } else {
            env->obstacle_count++;
        }
    }
}

void display_environment(Environment *env) {
    printf("Location of the robot: (%d, %d)\n", env->robot.x, env->robot.y);
    printf("Obstacles:\n");
    for (int i = 0; i < env->obstacle_count; i++) {
        printf("Obstacle %d: (%d, %d)\n", i + 1, env->obstacles[i].x, env->obstacles[i].y);
    }
    printf("\n");
}

int check_collision(Environment *env, int new_x, int new_y) {
    for (int i = 0; i < env->obstacle_count; i++) {
        if (env->obstacles[i].x == new_x && env->obstacles[i].y == new_y) {
            return 1;  // Collision Detected
        }
    }
    return 0;  // No Collision
}

void move_robot(Environment *env, char direction) {
    int new_x = env->robot.x;
    int new_y = env->robot.y;

    switch (direction) {
        case 'w':
            new_y--;  // Move up
            break;
        case 's':
            new_y++;  // Move down
            break;
        case 'a':
            new_x--;  // Move left
            break;
        case 'd':
            new_x++;  // Move right
            break;
        default:
            printf("Invalid input! Use 'w', 'a', 's', 'd' to move.\n");
            return;
    }

    if (new_x < 0 || new_x >= WORLD_SIZE || new_y < 0 || new_y >= WORLD_SIZE) {
        printf("Out of bounds! The robot can't move there.\n");
    } else if (check_collision(env, new_x, new_y)) {
        printf("Collision detected! The robot can't move there.\n");
    } else {
        env->robot.x = new_x;
        env->robot.y = new_y;
        printf("Moved robot to (%d, %d)\n", env->robot.x, env->robot.y);
    }
}

void command_loop(Environment *env) {
    char command;
    printf("Control the robot with 'w' (up), 's' (down), 'a' (left), 'd' (right), or 'q' to quit.\n");
    while (1) {
        display_environment(env);
        printf("Enter command: ");
        command = getchar();
        getchar();  // Consume newline
        if (command == 'q') {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
        move_robot(env, command);
    }
}

int main() {
    srand(time(NULL));
    Environment env;
    initialize_environment(&env);
    command_loop(&env);
    return 0;
}