//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_MAX_ALTITUDE 100
#define DRONE_MIN_ALTITUDE 0
#define DRONE_SPEED 5
#define DRONE_DESCENT_RATE 3

typedef struct {
    int altitude;
    char direction[10];
} Drone;

void init_drone(Drone *drone) {
    drone->altitude = 0;
    strcpy(drone->direction, "hover");
}

void take_off(Drone *drone) {
    if (drone->altitude < DRONE_MAX_ALTITUDE) {
        drone->altitude += DRONE_SPEED;
        if (drone->altitude > DRONE_MAX_ALTITUDE) {
            drone->altitude = DRONE_MAX_ALTITUDE;
        }
        printf("Drone taking off! Current altitude: %d\n", drone->altitude);
    } else {
        printf("Drone already at max altitude!\n");
    }
}

void land(Drone *drone) {
    if (drone->altitude > DRONE_MIN_ALTITUDE) {
        drone->altitude -= DRONE_DESCENT_RATE;
        if (drone->altitude < DRONE_MIN_ALTITUDE) {
            drone->altitude = DRONE_MIN_ALTITUDE;
        }
        printf("Drone descending! Current altitude: %d\n", drone->altitude);
    } else {
        printf("Drone already on the ground!\n");
    }
}

void move_direction(Drone *drone, const char *direction) {
    strcpy(drone->direction, direction);
    printf("Drone moving %s!\n", drone->direction);
}

void display_status(Drone *drone) {
    printf("Current Status of Drone:\n");
    printf("Altitude: %d\n", drone->altitude);
    printf("Direction: %s\n", drone->direction);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void drone_control(Drone *drone) {
    char command;

    while (1) {
        display_status(drone);
        printf("Command: [w] Take Off | [s] Land | [a] Move Left | [d] Move Right | [q] Quit\n");
        command = getchar();
        while(getchar() != '\n'); // clear input buffer
        
        switch (command) {
            case 'w':
                take_off(drone);
                break;
            case 's':
                land(drone);
                break;
            case 'a':
                move_direction(drone, "left");
                break;
            case 'd':
                move_direction(drone, "right");
                break;
            case 'q':
                printf("Exiting drone control...\n");
                return;
            default:
                printf("Invalid command! Please try again.\n");
                break;
        }
        sleep(1); // Simulate wait time for commands
    }
}

int main() {
    Drone drone;
    init_drone(&drone);
    drone_control(&drone);
    return 0;
}