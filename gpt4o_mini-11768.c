//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define ROBOT_RADIUS 5
#define OBSTACLE_RADIUS 10

typedef struct {
    int x;
    int y;
    int speed;
    char direction;
} Robot;

// Function Prototypes
void initializeRobot(Robot* robot);
void setSpeed(Robot* robot, int speed);
void moveRobot(Robot* robot);
char getUserInput();
void updatePosition(Robot* robot);
int detectObstacle(Robot* robot, int obstacle_x, int obstacle_y);
void signalHandler(int signum);
void clearScreen();

int main() {
    // Set up signal handling for graceful exit
    signal(SIGINT, signalHandler);

    Robot robot;
    initializeRobot(&robot);

    // Main control loop
    while (1) {
        clearScreen();
        printf("Robot Control System\n");
        printf("----------------------\n");
        printf("Current Position: (%d, %d)\n", robot.x, robot.y);
        printf("Current Speed: %d\n", robot.speed);
        printf("Current Direction: %c\n", robot.direction);
        printf("Use WASD to move, R to increase speed, F to decrease speed, Q to quit.\n");

        char input = getUserInput();
        
        switch (input) {
            case 'W':
            case 'w':
                robot.direction = 'N'; // North
                break;
            case 'A':
            case 'a':
                robot.direction = 'W'; // West
                break;
            case 'S':
            case 's':
                robot.direction = 'S'; // South
                break;
            case 'D':
            case 'd':
                robot.direction = 'E'; // East
                break;
            case 'R':
            case 'r':
                setSpeed(&robot, robot.speed + 10);
                break;
            case 'F':
            case 'f':
                setSpeed(&robot, robot.speed - 10);
                break;
            case 'Q':
            case 'q':
                exit(0);
                break;
            default:
                printf("Invalid Input! Please use WASD, R, F, or Q.\n");
                continue;
        }

        updatePosition(&robot);

        // Simulate obstacle detection
        int obstacle_x = 30, obstacle_y = 30; // Example static obstacle
        if (detectObstacle(&robot, obstacle_x, obstacle_y)) {
            printf("Obstacle detected! Adjusting movement.\n");
            robot.speed = MIN_SPEED; // Stop on obstacle detection
        }

        // Move robot
        moveRobot(&robot);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

void initializeRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->speed = 50; // Start with speed 50
    robot->direction = 'N'; // Default direction is north
}

void setSpeed(Robot* robot, int speed) {
    if (speed > MAX_SPEED) {
        robot->speed = MAX_SPEED;
    } else if (speed < MIN_SPEED) {
        robot->speed = MIN_SPEED;
    } else {
        robot->speed = speed;
    }
    printf("Speed set to: %d\n", robot->speed);
}

void updatePosition(Robot* robot) {
    switch (robot->direction) {
        case 'N':
            robot->y += robot->speed / 10; // Speed affects y-coordinate
            break;
        case 'S':
            robot->y -= robot->speed / 10;
            break;
        case 'E':
            robot->x += robot->speed / 10;
            break;
        case 'W':
            robot->x -= robot->speed / 10;
            break;
        default:
            break;
    }
}

void moveRobot(Robot* robot) {
    printf("Robot moved to new position: (%d, %d)\n", robot->x, robot->y);
}

int detectObstacle(Robot* robot, int obstacle_x, int obstacle_y) {
    int distance = ((robot->x - obstacle_x) * (robot->x - obstacle_x)) +
                   ((robot->y - obstacle_y) * (robot->y - obstacle_y));
    return distance < (ROBOT_RADIUS + OBSTACLE_RADIUS) * (ROBOT_RADIUS + OBSTACLE_RADIUS);
}

char getUserInput() {
    struct termios oldt, newt;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void signalHandler(int signum) {
    printf("\nExiting Robot Control System.\n");
    exit(0);
}

void clearScreen() {
    printf("\033[H\033[J");
}