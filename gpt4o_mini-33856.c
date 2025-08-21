//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_ROBOTS 3

typedef struct {
    int id;
    int x, y;
} Robot;

char grid[GRID_SIZE][GRID_SIZE];
Robot robots[NUM_ROBOTS];
pthread_mutex_t lock;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid() {
    system("clear"); // Clears the terminal for better visualization
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void *move_robot(void *arg) {
    Robot *robot = (Robot *)arg;

    while (1) {
        pthread_mutex_lock(&lock);
        grid[robot->y][robot->x] = '.'; // Clear previous position

        // Random move generation
        int direction = rand() % 4; // 0: Up, 1: Down, 2: Left, 3: Right
        switch (direction) {
            case 0:
                if (robot->y > 0) robot->y--;
                break; // Move Up
            case 1:
                if (robot->y < GRID_SIZE - 1) robot->y++;
                break; // Move Down
            case 2:
                if (robot->x > 0) robot->x--;
                break; // Move Left
            case 3:
                if (robot->x < GRID_SIZE - 1) robot->x++;
                break; // Move Right
        }
        
        // Place the robot in new position
        grid[robot->y][robot->x] = 'R'; // Mark robot's position
        pthread_mutex_unlock(&lock);
        
        print_grid(); // Display grid
        usleep(500000); // Sleep for half a second
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t threads[NUM_ROBOTS];
    pthread_mutex_init(&lock, NULL);
    initialize_grid();
    
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        grid[robots[i].y][robots[i].x] = 'R'; // Place robot at random start
        pthread_create(&threads[i], NULL, move_robot, &robots[i]);
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}