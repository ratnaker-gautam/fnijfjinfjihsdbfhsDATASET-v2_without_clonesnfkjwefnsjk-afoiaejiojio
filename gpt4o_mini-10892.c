//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_ALTITUDE 100
#define MIN_ALTITUDE 0

typedef struct {
    int altitude;
    int direction; // 0: stationary, 1: forward, 2: backward, 3: left, 4: right
} Drone;

void init_drone(Drone *drone) {
    drone->altitude = MIN_ALTITUDE;
    drone->direction = 0;
}

void print_drone_status(Drone *drone) {
    printf("\rDrone Altitude: %d | Direction: %d", drone->altitude, drone->direction);
    fflush(stdout);
}

int getch() {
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

void change_direction(Drone *drone, char command) {
    switch (command) {
        case 'w': // Move forward
            drone->direction = 1;
            break;
        case 's': // Move backward
            drone->direction = 2;
            break;
        case 'a': // Move left
            drone->direction = 3;
            break;
        case 'd': // Move right
            drone->direction = 4;
            break;
        case 'x': // Stop
            drone->direction = 0;
            break;
    }
}

void change_altitude(Drone *drone, char command) {
    switch (command) {
        case 'u': // Ascend
            if (drone->altitude < MAX_ALTITUDE) {
                drone->altitude += 1;
            }
            break;
        case 'd': // Descend
            if (drone->altitude > MIN_ALTITUDE) {
                drone->altitude -= 1;
            }
            break;
    }
}

int main() {
    Drone myDrone;
    init_drone(&myDrone);
    
    printf("Drone Remote Control\n");
    printf("Control the drone using the following keys:\n");
    printf("w: Forward, s: Backward, a: Left, d: Right, u: Ascend, d: Descend, x: Stop, q: Quit\n");
    
    while (1) {
        print_drone_status(&myDrone);
        char command = getch();
        
        if (command == 'q') {
            break;
        }
        
        change_direction(&myDrone, command);
        change_altitude(&myDrone, command);
    }
    
    printf("\nShutting down drone controller...\n");
    return 0;
}