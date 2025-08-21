//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_MOVES 20

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char grid[GRID_SIZE][GRID_SIZE];
    pthread_mutex_t lock;
} Robot;

void initialize_grid(Robot *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            robot->grid[i][j] = '.';
        }
    }
    robot->grid[robot->pos.x][robot->pos.y] = 'R';
}

void print_grid(Robot *robot) {
    pthread_mutex_lock(&robot->lock);
    
    system("clear"); // Clear the terminal for better visibility
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", robot->grid[i][j]);
        }
        printf("\n");
    }

    pthread_mutex_unlock(&robot->lock);
}

void move_robot(Robot *robot, int dx, int dy) {
    pthread_mutex_lock(&robot->lock);

    int new_x = robot->pos.x + dx;
    int new_y = robot->pos.y + dy;

    if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
        robot->grid[robot->pos.x][robot->pos.y] = '.';
        robot->pos.x = new_x;
        robot->pos.y = new_y;
        robot->grid[new_x][new_y] = 'R';
    }

    pthread_mutex_unlock(&robot->lock);
}

void *robot_controller(void *arg) {
    Robot *robot = (Robot *)arg;
    srand(time(0));

    for (int i = 0; i < NUM_MOVES; i++) {
        int move = rand() % 4;
        switch (move) {
            case 0: move_robot(robot, -1, 0); break; // Up
            case 1: move_robot(robot, 1, 0); break;  // Down
            case 2: move_robot(robot, 0, -1); break; // Left
            case 3: move_robot(robot, 0, 1); break;  // Right
        }
        print_grid(robot);
        usleep(500000); // Wait 500ms for visibility
    }

    return NULL;
}

int main() {
    Robot robot;
    robot.pos.x = GRID_SIZE / 2;
    robot.pos.y = GRID_SIZE / 2;
    pthread_mutex_init(&robot.lock, NULL);
    initialize_grid(&robot);
    print_grid(&robot);

    pthread_t robot_thread;
    pthread_create(&robot_thread, NULL, robot_controller, (void *)&robot);
    
    pthread_join(robot_thread, NULL);
    pthread_mutex_destroy(&robot.lock);
    return 0;
}