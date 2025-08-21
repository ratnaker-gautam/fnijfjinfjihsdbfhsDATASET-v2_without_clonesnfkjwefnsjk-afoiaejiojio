//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: visionary
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>

#define GRID_SIZE 10
#define NUM_ROBOTS 5

typedef struct {
    int x, y;
    int id;
    char symbol;
    int is_active;
} Robot;

Robot robots[NUM_ROBOTS];
char grid[GRID_SIZE][GRID_SIZE];

void clear_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void place_robot(Robot *robot) {
    grid[robot->x][robot->y] = robot->symbol;
}

void remove_robot(Robot *robot) {
    grid[robot->x][robot->y] = '.';
}

void print_grid() {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void *robot_movement(void *arg) {
    Robot *robot = (Robot *)arg;
    int moves[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // Down, Right, Up, Left

    while (robot->is_active) {
        remove_robot(robot);
        
        // Choose a random move
        int direction = rand() % 4;
        robot->x += moves[direction][0];
        robot->y += moves[direction][1];

        // Check boundaries
        if (robot->x < 0) robot->x = 0;
        if (robot->x >= GRID_SIZE) robot->x = GRID_SIZE - 1;
        if (robot->y < 0) robot->y = 0;
        if (robot->y >= GRID_SIZE) robot->y = GRID_SIZE - 1;

        place_robot(robot);
        print_grid();
        usleep(500000); // Sleep for 0.5 seconds
    }

    return NULL;
}

void signal_handler(int signal) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].is_active = 0;
    }
    printf("\nExiting gracefully...\n");
    exit(0);
}

int main() {
    srand(time(NULL));
    signal(SIGINT, signal_handler); // Handle Ctrl+C

    clear_grid();
    pthread_t threads[NUM_ROBOTS];

    // Initialize robots
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        robots[i].id = i;
        robots[i].symbol = 'A' + i; // Assign different letters
        robots[i].is_active = 1;

        place_robot(&robots[i]);
        
        if (pthread_create(&threads[i], NULL, robot_movement, (void *)&robots[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    while (1) {
        sleep(1);
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}