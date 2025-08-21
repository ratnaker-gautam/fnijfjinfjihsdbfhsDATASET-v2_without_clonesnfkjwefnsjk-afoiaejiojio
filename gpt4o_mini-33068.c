//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define GRID_SIZE 20
#define MAX_MOVEMENTS 100

// Robot structure
typedef struct {
    int x;
    int y;
    int direction; // 0: North, 1: East, 2: South, 3: West
} Robot;

// Movement commands
typedef enum {
    MOVE_FORWARD,
    TURN_LEFT,
    TURN_RIGHT,
    DISPLAY_POSITION,
    EXIT
} Command;

// Grid representation
char grid[GRID_SIZE][GRID_SIZE];

// Function declarations
void *control_robot(void *arg);
void initialize_grid();
void display_grid(Robot *robot);
void move_forward(Robot *robot);
void turn_left(Robot *robot);
void turn_right(Robot *robot);
Command get_command();

int main() {
    pthread_t robot_thread;
    Robot robot = {GRID_SIZE / 2, GRID_SIZE / 2, 0}; // Start in the middle, facing North

    initialize_grid();

    // Start the robot control thread
    pthread_create(&robot_thread, NULL, control_robot, (void*)&robot);

    // Main command loop
    while (1) {
        Command cmd = get_command();
        if (cmd == EXIT) {
            printf("Exiting...\n");
            pthread_cancel(robot_thread);
            break;
        } else if (cmd == DISPLAY_POSITION) {
            display_grid(&robot);
        } else {
            printf("Executing command...\n");
            switch (cmd) {
                case MOVE_FORWARD:
                    move_forward(&robot);
                    break;
                case TURN_LEFT:
                    turn_left(&robot);
                    break;
                case TURN_RIGHT:
                    turn_right(&robot);
                    break;
                default:
                    break;
            }
        }
    }

    pthread_join(robot_thread, NULL);
    return 0;
}

void *control_robot(void *arg) {
    Robot *robot = (Robot *)arg;
    while (1) {
        // This could be used to update robot status or perform scheduled tasks
        usleep(500000); // Sleep for 0.5 seconds for simulation purpose
    }
}

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void display_grid(Robot *robot) {
    system("clear"); // Clear the console
    grid[robot->y][robot->x] = 'R'; // Mark robot's current position
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    grid[robot->y][robot->x] = '.'; // Reset the position for next display
}

void move_forward(Robot *robot) {
    switch (robot->direction) {
        case 0: // North
            if (robot->y > 0) robot->y--;
            break;
        case 1: // East
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case 2: // South
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case 3: // West
            if (robot->x > 0) robot->x--;
            break;
    }
}

void turn_left(Robot *robot) {
    robot->direction = (robot->direction + 3) % 4; // Turn left
}

void turn_right(Robot *robot) {
    robot->direction = (robot->direction + 1) % 4; // Turn right
}

Command get_command() {
    int cmd;
    printf("Commands: 0 - Move Forward, 1 - Turn Left, 2 - Turn Right, 3 - Display Position, 4 - Exit\n");
    printf("Enter command: ");
    scanf("%d", &cmd);
    return (Command)cmd;
}