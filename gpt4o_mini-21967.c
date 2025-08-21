//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_ROBOTS 4
#define GRID_SIZE 10

typedef struct {
    int id;
    int x, y;
} Robot;

Robot robots[MAX_ROBOTS];
pthread_mutex_t lock;

void *move_robot(void *arg) {
    Robot *robot = (Robot *)arg;
    srand(time(NULL) ^ (robot->id << 16));

    for (int steps = 0; steps < 10; steps++) {
        sleep(1); // Simulate some delay for movement
        int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right

        pthread_mutex_lock(&lock);
        switch (direction) {
            case 0: // move up
                if (robot->y > 0) robot->y--;
                break;
            case 1: // move down
                if (robot->y < GRID_SIZE - 1) robot->y++;
                break;
            case 2: // move left
                if (robot->x > 0) robot->x--;
                break;
            case 3: // move right
                if (robot->x < GRID_SIZE - 1) robot->x++;
                break;
        }
        printf("Robot %d moved to (%d, %d)\n", robot->id, robot->x, robot->y);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void print_grid() {
    pthread_mutex_lock(&lock);
    char grid[GRID_SIZE][GRID_SIZE] = {{'.'}};

    for (int i = 0; i < MAX_ROBOTS; i++) {
        grid[robots[i].y][robots[i].x] = 'R';
    }

    printf("\nGrid State:\n");
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t threads[MAX_ROBOTS];
    pthread_mutex_init(&lock, NULL);

    // Initialize robots in a random starting position
    for (int i = 0; i < MAX_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        printf("Robot %d starting at (%d, %d)\n", robots[i].id, robots[i].x, robots[i].y);
    }

    // Create threads for each robot
    for (int i = 0; i < MAX_ROBOTS; i++) {
        pthread_create(&threads[i], NULL, move_robot, (void *)&robots[i]);
    }

    // Print grid state every few seconds
    for (int i = 0; i < 10; i++) {
        sleep(2);
        print_grid();
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}