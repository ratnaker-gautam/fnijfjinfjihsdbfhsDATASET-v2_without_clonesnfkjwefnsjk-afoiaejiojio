//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_MAX_ALTITUDE 100
#define DRONE_MIN_ALTITUDE 0
#define DRONE_MAX_SPEED 10
#define DRONE_MIN_SPEED 0

typedef struct {
    int altitude;
    int speed;
    char direction; // 'N', 'S', 'E', 'W'
} Drone;

void initialize_drone(Drone *drone) {
    drone->altitude = 0;
    drone->speed = 0;
    drone->direction = 'N'; // Default direction North
}

void display_drone_status(Drone *drone) {
    printf("Drone Status:\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Speed: %d m/s\n", drone->speed);
    printf("Direction: %c\n", drone->direction);
}

int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void update_drone(Drone *drone) {
    char input;
    printf("Control the drone (i: up, k: down, j: left, l: right, w: accelerate, s: decelerate, q: quit): ");
    while ((input = getch()) != 'q') {
        switch (input) {
            case 'i':
                if (drone->altitude < DRONE_MAX_ALTITUDE) {
                    drone->altitude++;
                    printf("Ascending... Altitude: %d\n", drone->altitude);
                } else {
                    printf("Maximum altitude reached!\n");
                }
                break;

            case 'k':
                if (drone->altitude > DRONE_MIN_ALTITUDE) {
                    drone->altitude--;
                    printf("Descending... Altitude: %d\n", drone->altitude);
                } else {
                    printf("Minimum altitude reached!\n");
                }
                break;

            case 'j':
                drone->direction = (drone->direction == 'N') ? 'W' : 'N'; // toggle
                printf("Turning left... Now facing %c\n", drone->direction);
                break;

            case 'l':
                drone->direction = (drone->direction == 'N') ? 'E' : 'N'; // toggle
                printf("Turning right... Now facing %c\n", drone->direction);
                break;

            case 'w':
                if (drone->speed < DRONE_MAX_SPEED) {
                    drone->speed++;
                    printf("Accelerating... Speed: %d\n", drone->speed);
                } else {
                    printf("Maximum speed reached!\n");
                }
                break;

            case 's':
                if (drone->speed > DRONE_MIN_SPEED) {
                    drone->speed--;
                    printf("Decelerating... Speed: %d\n", drone->speed);
                } else {
                    printf("Minimum speed reached!\n");
                }
                break;

            default:
                printf("Invalid command!\n");
        }
        display_drone_status(drone);
    }
    printf("Quitting drone control...\n");
}

int main() {
    Drone my_drone;
    
    printf("Initializing Drone Control System...\n");
    initialize_drone(&my_drone);
    
    display_drone_status(&my_drone); // Show initial status
    
    update_drone(&my_drone);

    return 0;
}