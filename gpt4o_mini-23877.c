//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_ROBOTS 5
#define GRID_SIZE 10

typedef struct {
    int id;
    int x;
    int y;
    char direction;
} Robot;

Robot robots[MAX_ROBOTS];
pthread_mutex_t lock;

void* move_robot(void* arg) {
    Robot *robot = (Robot *)arg;
    int steps = 0;
    while (steps < 20) {
        pthread_mutex_lock(&lock);
        
        // Random direction change
        int change = rand() % 4;
        switch (change) {
        case 0: // Move Up
            if (robot->x > 0) robot->x--;
            robot->direction = 'U';
            break;
        case 1: // Move Down
            if (robot->x < GRID_SIZE - 1) robot->x++;
            robot->direction = 'D';
            break;
        case 2: // Move Left
            if (robot->y > 0) robot->y--;
            robot->direction = 'L';
            break;
        case 3: // Move Right
            if (robot->y < GRID_SIZE - 1) robot->y++;
            robot->direction = 'R';
            break;
        }
        
        printf("Robot %d moving %c to position (%d, %d)\n", robot->id, robot->direction, robot->x, robot->y);
        pthread_mutex_unlock(&lock);
        sleep(1); // Simulate time taken to move
        steps++;
    }
    return NULL;
}

void initialize_robots() {
    for (int i = 0; i < MAX_ROBOTS; i++) {
        robots[i].id = i + 1;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        robots[i].direction = ' ';
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t threads[MAX_ROBOTS];
    
    pthread_mutex_init(&lock, NULL);
    initialize_robots();
    
    for (int i = 0; i < MAX_ROBOTS; i++) {
        pthread_create(&threads[i], NULL, move_robot, (void*)&robots[i]);
    }
    
    for (int i = 0; i < MAX_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&lock);
    printf("All robots have completed their moves!\n");
    return 0;
}