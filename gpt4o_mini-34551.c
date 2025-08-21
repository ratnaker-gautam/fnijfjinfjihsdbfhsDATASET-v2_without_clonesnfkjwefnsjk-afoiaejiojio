//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_MAX_ALTITUDE 1000 // in meters
#define DRONE_MIN_ALTITUDE 0     // in meters
#define DRONE_SPEED_INCREMENT 20  // speed increases/decreases in m/s
#define DRONE_MAX_SPEED 100       // maximum speed of the drone
#define DRONE_MIN_SPEED 0         // minimum speed of the drone
#define BUTTON_UP 'w'
#define BUTTON_DOWN 's'
#define BUTTON_FORWARD 'a'
#define BUTTON_BACKWARD 'd'
#define BUTTON_HOVER 'h'
#define BUTTON_QUIT 'q'

typedef struct {
    int altitude; // in meters
    int speed;    // in m/s
    int x;        // x-axis position
    int y;        // y-axis position
    int flying;   // flying status (1: flying, 0: grounded)
} Drone;

Drone my_drone;

void initialize_drone() {
    my_drone.altitude = 0;
    my_drone.speed = 0;
    my_drone.x = 0;
    my_drone.y = 0;
    my_drone.flying = 0;
}

void take_off() {
    if (my_drone.altitude < DRONE_MAX_ALTITUDE) {
        my_drone.altitude += DRONE_SPEED_INCREMENT;
        my_drone.flying = 1;
        printf("Taking off... Current Altitude: %d meters\n", my_drone.altitude);
    } else {
        printf("Drone is already at maximum altitude!\n");
    }
}

void land() {
    if (my_drone.altitude > DRONE_MIN_ALTITUDE) {
        my_drone.altitude -= DRONE_SPEED_INCREMENT;
        if (my_drone.altitude == DRONE_MIN_ALTITUDE) {
            my_drone.flying = 0;
            printf("Landing... Drone has landed.\n");
        } else {
            printf("Descending... Current Altitude: %d meters\n", my_drone.altitude);
        }
    } else {
        printf("Drone is already on the ground!\n");
    }
}

void move_forward() {
    if (my_drone.flying) {
        my_drone.x += DRONE_SPEED_INCREMENT;
        printf("Moving forward... Current Position: (%d, %d)\n", my_drone.x, my_drone.y);
    } else {
        printf("Drone is not flying! Please take off before moving.\n");
    }
}

void move_backwards() {
    if (my_drone.flying) {
        my_drone.x -= DRONE_SPEED_INCREMENT;
        printf("Moving backwards... Current Position: (%d, %d)\n", my_drone.x, my_drone.y);
    } else {
        printf("Drone is not flying! Please take off before moving.\n");
    }
}

void hover() {
    if (my_drone.flying) {
        printf("Hovering at altitude: %d meters\n", my_drone.altitude);
    } else {
        printf("Drone is on the ground! Please take off.\n");
    }
}

void change_speed(int delta) {
    my_drone.speed += delta;
    if (my_drone.speed > DRONE_MAX_SPEED) {
        my_drone.speed = DRONE_MAX_SPEED;
    } else if (my_drone.speed < DRONE_MIN_SPEED) {
        my_drone.speed = DRONE_MIN_SPEED;
    }
    printf("Current Speed: %d m/s\n", my_drone.speed);
}

void *control_drone(void *arg) {
    char command;
    while (1) {
        command = getchar();
        switch (command) {
            case BUTTON_UP:
                take_off();
                break;
            case BUTTON_DOWN:
                land();
                break;
            case BUTTON_FORWARD:
                move_forward();
                break;
            case BUTTON_BACKWARD:
                move_backwards();
                break;
            case BUTTON_HOVER:
                hover();
                break;
            case BUTTON_QUIT:
                printf("Shutting down drone control...\n");
                exit(0);
                break;
            default:
                printf("Invalid command! Use 'w', 's', 'a', 'd', 'h', or 'q'.\n");
                break;
        }
    }
}

int main() {
    printf("Welcome to the Drone Control System!\n");
    printf("Control your drone with the following keys:\n");
    printf("'w' - Take Off\n");
    printf("'s' - Land\n");
    printf("'a' - Move Forward\n");
    printf("'d' - Move Backward\n");
    printf("'h' - Hover\n");
    printf("'q' - Quit\n");

    initialize_drone();

    pthread_t control_thread;
    pthread_create(&control_thread, NULL, control_drone, NULL);

    pthread_join(control_thread, NULL);
    return 0;
}