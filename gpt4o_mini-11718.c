//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_TRAJECTORY_POINTS 100
#define PI 3.14159265358979323846

// Robot structure to hold position and state
typedef struct {
    double x;
    double y;
    double theta; // Orientation in radians
    int running;
    pthread_mutex_t mutex;
} Robot;

// Command queue structure
typedef struct {
    char commands[MAX_TRAJECTORY_POINTS][MAX_COMMAND_LENGTH];
    int front;
    int rear;
    pthread_mutex_t mutex;
} CommandQueue;

// Global robot instance and command queue
Robot robot;
CommandQueue commandQueue;

// Function declarations
void initRobot(Robot *robot);
void *updateRobotPosition(void *arg);
void addCommand(const char* command);
void processCommands();
void executeCommand(const char *command);
void handleSignal(int signum);

// Initialize the robot
void initRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0; // Start facing 'east' (0 degrees)
    robot->running = 1;
    pthread_mutex_init(&robot->mutex, NULL);

    commandQueue.front = 0;
    commandQueue.rear = 0;
    pthread_mutex_init(&commandQueue.mutex, NULL);
}

// Add command to queue
void addCommand(const char* command) {
    pthread_mutex_lock(&commandQueue.mutex);
    strcpy(commandQueue.commands[commandQueue.rear++], command);
    commandQueue.rear %= MAX_TRAJECTORY_POINTS; // Circular queue
    pthread_mutex_unlock(&commandQueue.mutex);
}

// Update the robot's position based on current command
void *updateRobotPosition(void *arg) {
    while (robot.running) {
        processCommands();
        usleep(100000); // Sleep for 100 ms
    }
    return NULL;
}

// Process commands from the command queue
void processCommands() {
    pthread_mutex_lock(&commandQueue.mutex);
    if (commandQueue.front != commandQueue.rear) {
        executeCommand(commandQueue.commands[commandQueue.front++]);
        commandQueue.front %= MAX_TRAJECTORY_POINTS; // Circular queue
    }
    pthread_mutex_unlock(&commandQueue.mutex);
}

// Execute a command
void executeCommand(const char *command) {
    if (strcmp(command, "forward") == 0) {
        robot.x += cos(robot.theta);
        robot.y += sin(robot.theta);
    } else if (strcmp(command, "backward") == 0) {
        robot.x -= cos(robot.theta);
        robot.y -= sin(robot.theta);
    } else if (strcmp(command, "turn_left") == 0) {
        robot.theta -= PI / 18; // Turn left 10 degrees
    } else if (strcmp(command, "turn_right") == 0) {
        robot.theta += PI / 18; // Turn right 10 degrees
    } else if (strcmp(command, "stop") == 0) {
        robot.running = 0;
    } else {
        printf("Unknown command: %s\n", command);
    }

    printf("Current Position: (%.2f, %.2f), Orientation: %.2f radians\n", 
           robot.x, robot.y, robot.theta);
}

// Signal handler for cleanup
void handleSignal(int signum) {
    robot.running = 0;
    printf("\nStopping the robot...\n");
}

int main(int argc, char *argv[]) {
    signal(SIGINT, handleSignal); // Register signal handler

    // Initialize robot
    initRobot(&robot);

    // Start the update thread
    pthread_t thread;
    pthread_create(&thread, NULL, updateRobotPosition, NULL);

    // Command input loop
    char command[MAX_COMMAND_LENGTH];
    while (robot.running) {
        printf("Enter command (forward, backward, turn_left, turn_right, stop): ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove trailing newline
            addCommand(command);
        }
    }

    // Cleanup
    pthread_join(thread, NULL);
    pthread_mutex_destroy(&robot.mutex);
    pthread_mutex_destroy(&commandQueue.mutex);

    printf("Robot has stopped. Final Position: (%.2f, %.2f)\n", robot.x, robot.y);
    return 0;
}