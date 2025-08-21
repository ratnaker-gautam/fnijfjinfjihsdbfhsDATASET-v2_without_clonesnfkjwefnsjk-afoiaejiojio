//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10

typedef enum { EMPTY, OBSTACLE, TARGET } CellType;

typedef struct {
    int x, y;
} Position;

typedef struct {
    CellType grid[GRID_SIZE][GRID_SIZE];
    Position robot;
} Environment;

void initialize_environment(Environment *env) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            env->grid[i][j] = EMPTY; // Initialize all cells as empty
        }
    }
    // Place obstacles randomly in the grid
    for (int i = 0; i < 15; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        env->grid[x][y] = OBSTACLE;
    }
    
    // Place the robot at a starting position
    env->robot.x = rand() % GRID_SIZE;
    env->robot.y = rand() % GRID_SIZE;
    
    // Ensure the robot is not placed on an obstacle
    while (env->grid[env->robot.x][env->robot.y] == OBSTACLE) {
        env->robot.x = rand() % GRID_SIZE;
        env->robot.y = rand() % GRID_SIZE;
    }
    
    // Place a target randomly in the grid
    do {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (env->grid[x][y] == EMPTY) {
            env->grid[x][y] = TARGET;
            break;
        }
    } while (1);
}

void print_environment(const Environment *env) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == env->robot.x && j == env->robot.y) {
                printf("R "); // Robot position
            } else if (env->grid[i][j] == OBSTACLE) {
                printf("X "); // Obstacle position
            } else if (env->grid[i][j] == TARGET) {
                printf("T "); // Target position
            } else {
                printf(". "); // Empty position
            }
        }
        printf("\n");
    }
    printf("\n");
}

int move_robot(Environment *env, int dx, int dy) {
    int new_x = env->robot.x + dx;
    int new_y = env->robot.y + dy;

    if (new_x < 0 || new_x >= GRID_SIZE || new_y < 0 || new_y >= GRID_SIZE) {
        printf("Move out of bounds!\n");
        return 0;
    }
    
    if (env->grid[new_x][new_y] == OBSTACLE) {
        printf("Obstacle encountered! Move denied.\n");
        return 0;
    }

    env->robot.x = new_x;
    env->robot.y = new_y;

    if (env->grid[new_x][new_y] == TARGET) {
        printf("Target reached! Congratulations!\n");
        return 1; // Game over
    }

    return 0; // Continue the game
}

void random_move(Environment *env) {
    int dx = (rand() % 3) - 1; // Randomly choose -1, 0, or 1
    int dy = (rand() % 3) - 1; // Randomly choose -1, 0, or 1
    move_robot(env, dx, dy);
}

int main() {
    srand(time(NULL));
    Environment env;
    initialize_environment(&env);
    
    printf("Initial Environment:\n");
    print_environment(&env);

    int game_over = 0;
    while (!game_over) {
        usleep(500000); // Sleep for half a second
        random_move(&env);
        print_environment(&env);
        if (env.grid[env.robot.x][env.robot.y] == TARGET) {
            game_over = 1; // End the game if the target is reached
        }
    }

    return 0;
}