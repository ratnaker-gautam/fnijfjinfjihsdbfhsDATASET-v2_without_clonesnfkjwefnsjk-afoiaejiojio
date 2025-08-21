//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define STOP 0
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Struct to represent the robot
typedef struct {
    int x;
    int y;
    int direction; // 0: up, 1: right, 2: down, 3: left
} Robot;

// Function prototypes
void init_robot(Robot* robot);
void move_robot(Robot* robot, int command);
void print_position(Robot* robot);
int kbhit(void);

// Function to initialize the robot's position
void init_robot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = 0; // Facing up
}

// Function to move the robot based on given command
void move_robot(Robot* robot, int command) {
    switch (command) {
        case FORWARD:
            if (robot->direction == 0) robot->y++;
            else if (robot->direction == 1) robot->x++;
            else if (robot->direction == 2) robot->y--;
            else if (robot->direction == 3) robot->x--;
            break;
        case BACKWARD:
            if (robot->direction == 0) robot->y--;
            else if (robot->direction == 1) robot->x--;
            else if (robot->direction == 2) robot->y++;
            else if (robot->direction == 3) robot->x++;
            break;
        case LEFT:
            robot->direction = (robot->direction + 3) % 4; // Turn left
            break;
        case RIGHT:
            robot->direction = (robot->direction + 1) % 4; // Turn right
            break;
        case STOP:
            printf("Robot stopped at [%d, %d]\n", robot->x, robot->y);
            break;
        default:
            printf("Invalid command\n");
    }
}

// Function to print the robot's current position
void print_position(Robot* robot) {
    printf("Current Position: [%d, %d] facing %d\n", robot->x, robot->y, robot->direction);
}

// Function to check if a key has been pressed
int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; 
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

// Main function
int main() {
    Robot my_robot;
    init_robot(&my_robot);
    int command = STOP;

    printf("Control the robot using W (Forward), S (Backward), A (Left), D (Right), Q (Quit)\n");

    while (1) {
        if (kbhit()) {
            char input = getchar();
            switch (input) {
                case 'w': case 'W':
                    command = FORWARD;
                    move_robot(&my_robot, command);
                    break;
                case 's': case 'S':
                    command = BACKWARD;
                    move_robot(&my_robot, command);
                    break;
                case 'a': case 'A':
                    command = LEFT;
                    move_robot(&my_robot, command);
                    break;
                case 'd': case 'D':
                    command = RIGHT;
                    move_robot(&my_robot, command);
                    break;
                case 'q': case 'Q':
                    printf("Exiting the program. Final Position:\n");
                    print_position(&my_robot);
                    exit(0);
                    break;
                default:
                    command = STOP;
                    move_robot(&my_robot, command);
                    break;
            }
            print_position(&my_robot);
        }
        usleep(100000); // Sleep for 100ms to avoid busy-waiting
    }

    return 0;
}