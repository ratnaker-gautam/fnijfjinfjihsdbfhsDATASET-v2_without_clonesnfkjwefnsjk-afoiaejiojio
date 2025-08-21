//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_SPEED 10
#define MIN_SPEED 0

typedef struct {
    int speed;
    int direction; // 0: forward, 1: backward
    int is_running;
} Vehicle;

Vehicle rc_vehicle;

void *vehicle_status(void *arg) {
    while (1) {
        if (rc_vehicle.is_running) {
            printf("Vehicle is running at speed %d in direction %s\n",
                   rc_vehicle.speed, 
                   rc_vehicle.direction == 0 ? "FORWARD" : "BACKWARD");
        } else {
            printf("Vehicle is stopped.\n");
        }
        sleep(1);
    }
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

void control_vehicle() {
    char command;
    while (1) {
        command = getch();
        
        switch(command) {
            case 'w': // move forward
                if (rc_vehicle.speed < MAX_SPEED) {
                    rc_vehicle.speed++;
                }
                rc_vehicle.direction = 0;
                rc_vehicle.is_running = 1;
                break;
            case 's': // move backward
                if (rc_vehicle.speed < MAX_SPEED) {
                    rc_vehicle.speed++;
                }
                rc_vehicle.direction = 1;
                rc_vehicle.is_running = 1;
                break;
            case 'a': // turn left
                printf("Turning Left\n");
                break;
            case 'd': // turn right
                printf("Turning Right\n");
                break;
            case 'x': // stop
                rc_vehicle.is_running = 0;
                rc_vehicle.speed = MIN_SPEED;
                printf("Vehicle Stopped\n");
                break;
            case 'q': // quit
                rc_vehicle.is_running = 0;
                rc_vehicle.speed = MIN_SPEED;
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Unknown command: %c\n", command);
                break;
        }
    }
}

int main() {
    rc_vehicle.speed = 0;
    rc_vehicle.direction = 0;
    rc_vehicle.is_running = 0;

    pthread_t status_thread;
    pthread_create(&status_thread, NULL, vehicle_status, NULL);

    printf("Remote Control Vehicle Simulation\n");
    printf("Press 'w' to move forward, 's' to move backward, 'a' to turn left,\n");
    printf("'d' to turn right, 'x' to stop, and 'q' to quit.\n");

    control_vehicle();

    pthread_join(status_thread, NULL);
    return 0;
}