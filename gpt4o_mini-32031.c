//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Define the robot movement directions
#define MOVE_FORWARD 'w'
#define MOVE_BACKWARD 's'
#define MOVE_LEFT 'a'
#define MOVE_RIGHT 'd'
#define STOP 'x'

// Function to set terminal settings for non-canonical mode
void setTerminalSettings() {
    struct termios newtio;
    tcgetattr(STDIN_FILENO, &newtio);
    newtio.c_lflag &= ~(ICANON | ECHO); // Set to non-canonical mode and turn off echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newtio);
}

// Function to reset terminal settings
void resetTerminalSettings(struct termios oldtio) {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldtio);
}

// Function to check if data is available to read on stdin
int kbhit() {
    struct termios oldtio, newtio;
    int oldfildes = fcntl(STDIN_FILENO, F_GETFL);
    tcgetattr(STDIN_FILENO, &oldtio);
    newtio = oldtio;
    newtio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newtio);
    fcntl(STDIN_FILENO, F_SETFL, oldfildes | O_NONBLOCK);
    char buf;
    int n = read(STDIN_FILENO, &buf, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldtio);
    fcntl(STDIN_FILENO, F_SETFL, oldfildes); 
    return n;
}

// Function to move the robot
void moveRobot(char direction) {
    switch (direction) {
        case MOVE_FORWARD:
            printf("Robot is moving forward!\n");
            break;
        case MOVE_BACKWARD:
            printf("Robot is moving backward!\n");
            break;
        case MOVE_LEFT:
            printf("Robot is turning left!\n");
            break;
        case MOVE_RIGHT:
            printf("Robot is turning right!\n");
            break;
        case STOP:
            printf("Robot has stopped!\n");
            break;
        default:
            printf("Unknown command!\n");
            break;
    }
}

int main() {
    struct termios oldtio;
    tcgetattr(STDIN_FILENO, &oldtio); // Save old terminal attributes
    setTerminalSettings(); // Set new terminal settings

    char command;
    printf("Control the Robot!\n");
    printf("Commands:\n");
    printf("  w: Move Forward\n");
    printf("  s: Move Backward\n");
    printf("  a: Turn Left\n");
    printf("  d: Turn Right\n");
    printf("  x: Stop\n");
    printf("Press 'q' to quit.\n");

    while (1) {
        if (kbhit()) {
            command = getchar();
            if (command == 'q') {
                printf("Exiting the robot control.\n");
                break;
            }
            moveRobot(command);
        }
        usleep(100000); // Sleep for 100ms to prevent busy waiting
    }

    resetTerminalSettings(oldtio); // Reset terminal settings before exit
    return 0;
}