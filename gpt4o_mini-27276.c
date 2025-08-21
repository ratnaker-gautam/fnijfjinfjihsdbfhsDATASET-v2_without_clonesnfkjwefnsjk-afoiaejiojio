//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#define NUM_MOVEMENTS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int running;
} Robot;

Robot robot;

void initialize_robot(Robot *r) {
    r->position.x = 0;
    r->position.y = 0;
    r->running = 1;
}

void shutdown_robot() {
    robot.running = 0;
}

void *move_robot(void *arg) {
    const char *directions[NUM_MOVEMENTS] = {"up", "down", "left", "right", "pause"};
    
    for (int i = 0; robot.running; i++) {
        int delay = rand() % 3 + 1; // random delay between 1 and 3 seconds
        sleep(delay);
        
        int move = rand() % NUM_MOVEMENTS;
        
        switch (move) {
            case 0: 
                robot.position.y++;
                printf("Moving up to (%d, %d)\n", robot.position.x, robot.position.y);
                break;
            case 1:
                robot.position.y--;
                printf("Moving down to (%d, %d)\n", robot.position.x, robot.position.y);
                break;
            case 2:
                robot.position.x--;
                printf("Moving left to (%d, %d)\n", robot.position.x, robot.position.y);
                break;
            case 3:
                robot.position.x++;
                printf("Moving right to (%d, %d)\n", robot.position.x, robot.position.y);
                break;
            case 4:
                printf("Pausing at (%d, %d)\n", robot.position.x, robot.position.y);
                break;
        }

        // Check if robot needs to shut down after a few movements
        if (i >= 20) {
            shutdown_robot();
        }
    }
    
    return NULL;
}

void signal_handler(int signal) {
    printf("\nReceived signal %d. Shutting down the robot.\n", signal);
    shutdown_robot();
}

int main() {
    srand(time(NULL));
    
    // Register signal handler for graceful shutdown
    signal(SIGINT, signal_handler);
    
    initialize_robot(&robot);
    
    pthread_t robot_thread;
    if (pthread_create(&robot_thread, NULL, move_robot, NULL) != 0) {
        fprintf(stderr, "Error creating robot thread\n");
        return EXIT_FAILURE;
    }

    printf("Robot is running. Press Ctrl+C to stop.\n");
    
    // Wait for the robot thread to finish
    pthread_join(robot_thread, NULL);
    
    printf("Robot has stopped. Final position: (%d, %d)\n", robot.position.x, robot.position.y);
    return EXIT_SUCCESS;
}