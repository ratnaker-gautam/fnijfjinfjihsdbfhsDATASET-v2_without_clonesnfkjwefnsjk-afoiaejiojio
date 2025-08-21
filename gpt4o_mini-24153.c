//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define GRID_SIZE 10
#define NUM_ROBOTS 3

typedef enum { MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT, STAY } Direction;

typedef struct {
    int id;
    int x;
    int y;
    Direction direction;
    pthread_mutex_t lock;
} Robot;

Robot robots[NUM_ROBOTS];
sem_t grid[GRID_SIZE][GRID_SIZE];

void init_robots() {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        robots[i].direction = STAY;
        pthread_mutex_init(&robots[i].lock, NULL);
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int found = 0;
            for (int k = 0; k < NUM_ROBOTS; k++) {
                if (robots[k].x == i && robots[k].y == j) {
                    printf("R%d ", k);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int move_robot(Robot *robot) {
    int new_x = robot->x;
    int new_y = robot->y;

    switch (robot->direction) {
        case MOVE_UP: new_x = (robot->x - 1 + GRID_SIZE) % GRID_SIZE; break;
        case MOVE_DOWN: new_x = (robot->x + 1) % GRID_SIZE; break;
        case MOVE_LEFT: new_y = (robot->y - 1 + GRID_SIZE) % GRID_SIZE; break;
        case MOVE_RIGHT: new_y = (robot->y + 1) % GRID_SIZE; break;
        case STAY: return 0;
    }

    // Attempt to move
    if (sem_trywait(&grid[new_x][new_y]) == 0) {
        pthread_mutex_lock(&robot->lock);
        sem_post(&grid[robot->x][robot->y]); // free old spot
        robot->x = new_x;
        robot->y = new_y;
        pthread_mutex_unlock(&robot->lock);
        return 1;
    }

    return 0; // Move was unsuccessful
}

void* robot_routine(void *arg) {
    Robot *robot = (Robot *)arg;

    while (1) {
        // Randomly choose a direction
        robot->direction = rand() % 5;

        if (move_robot(robot)) {
            printf("Robot %d moved to (%d, %d) direction: %d\n", robot->id, robot->x, robot->y, robot->direction);
        } else {
            printf("Robot %d couldn't move from (%d, %d)\n", robot->id, robot->x, robot->y);
        }

        print_grid();
        sleep(1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize semaphore grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            sem_init(&grid[i][j], 0, 1);
        }
    }

    init_robots();
    
    pthread_t robot_threads[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_create(&robot_threads[i], NULL, robot_routine, (void *)&robots[i]);
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(robot_threads[i], NULL);
    }

    // Clean up semaphores
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            sem_destroy(&grid[i][j]);
        }
    }

    return 0;
}