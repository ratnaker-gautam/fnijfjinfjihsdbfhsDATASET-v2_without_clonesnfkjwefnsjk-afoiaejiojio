//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define GRID_SIZE 10
#define NUM_MOVES 4

typedef struct {
    int x;
    int y;
    pthread_mutex_t lock;
} Robot;

typedef struct {
    int dx;
    int dy;
} Move;

Move directions[NUM_MOVES] = {
    {0, 1},   // Right
    {0, -1},  // Left
    {1, 0},   // Down
    {-1, 0}   // Up
};

void* move_robot(void* arg) {
    Robot* robot = (Robot*)arg;
    int moves_count = 0;

    while(1) {
        pthread_mutex_lock(&robot->lock);
        
        int direction = rand() % NUM_MOVES;  // Pick a random move
        int new_x = robot->x + directions[direction].dx;
        int new_y = robot->y + directions[direction].dy;

        // Check boundaries first
        if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
            // Simulate paranoia: ensure the new position is not under "surveillance"
            if (!is_under_surveillance(new_x, new_y)) {
                robot->x = new_x;
                robot->y = new_y;
                moves_count++;
                printf("Robot moved to (%d, %d)\n", robot->x, robot->y);
            } else {
                printf("Movement to (%d, %d) blocked due to paranoia!\n", new_x, new_y);
            }
        }
        pthread_mutex_unlock(&robot->lock);
        usleep(100000); // Wait for 0.1 seconds before moving again
    }
    return NULL;
}

int is_under_surveillance(int x, int y) {
    // This function simulates paranoia by checking if the position is "under surveillance"
    // In this case, let's pretend we have a simplistic surveillance system
    if ((x == 5 && y == 5) || (x == 3 && y == 3)) {
        return 1; // Under surveillance
    }
    return 0; // Not under surveillance
}

int main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    pthread_mutex_init(&robot.lock, NULL);

    printf("Initialized Robot at position (%d, %d)\n", robot.x, robot.y);
    
    pthread_t robot_thread;
    if(pthread_create(&robot_thread, NULL, move_robot, &robot) != 0) {
        fprintf(stderr, "Error creating robot thread\n");
        return 1;
    }

    // Main loop - just wait for user input to exit
    char input;
    while(1) {
        printf("Press 'q' to quit the simulation...\n");
        input = getchar();
        if (input == 'q') {
            printf("Shutting down the robot due to user quit.\n");
            break;
        }
    }

    // Clean up
    pthread_cancel(robot_thread);
    pthread_join(robot_thread, NULL);
    pthread_mutex_destroy(&robot.lock);
    
    printf("Robot terminated safely.\n");
    return 0;
}