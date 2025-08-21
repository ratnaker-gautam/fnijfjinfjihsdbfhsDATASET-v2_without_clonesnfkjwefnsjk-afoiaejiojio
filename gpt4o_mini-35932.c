//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function
#include <math.h>

#define PI 3.14159265358979
#define MAX_SPEED 10
#define MIN_SPEED 0
#define TURN_ANGLE_LIMIT 30

typedef struct Drone {
    float x_position;   // X position in meters
    float y_position;   // Y position in meters
    float z_position;   // Height in meters
    float speed;        // Current speed in m/s
    float orientation;  // Angle in degrees (0 = North)
} Drone;

void initialize_drone(Drone *drone) {
    drone->x_position = 0.0;
    drone->y_position = 0.0;
    drone->z_position = 0.0;
    drone->speed = MIN_SPEED;
    drone->orientation = 0.0; // Facing North
}

void update_position(Drone *drone, float time_step) {
    float radians = drone->orientation * (PI / 180.0);
    drone->x_position += drone->speed * cosf(radians) * time_step;
    drone->y_position += drone->speed * sinf(radians) * time_step;
    printf("Updated Position: (%.2f, %.2f, %.2f)\n", drone->x_position, drone->y_position, drone->z_position);
}

void increase_speed(Drone *drone) {
    if (drone->speed < MAX_SPEED) {
        drone->speed++;
        printf("Increased Speed: %.2f m/s\n", drone->speed);
    } else {
        printf("Maximum speed reached!\n");
    }
}

void decrease_speed(Drone *drone) {
    if (drone->speed > MIN_SPEED) {
        drone->speed--;
        printf("Decreased Speed: %.2f m/s\n", drone->speed);
    } else {
        printf("Minimum speed reached!\n");
    }
}

void turn_left(Drone *drone) {
    drone->orientation += TURN_ANGLE_LIMIT;
    if (drone->orientation >= 360) {
        drone->orientation -= 360;
    }
    printf("Turned Left to orientation: %.2f degrees\n", drone->orientation);
}

void turn_right(Drone *drone) {
    drone->orientation -= TURN_ANGLE_LIMIT;
    if (drone->orientation < 0) {
        drone->orientation += 360;
    }
    printf("Turned Right to orientation: %.2f degrees\n", drone->orientation);
}

void ascend(Drone *drone) {
    drone->z_position++;
    printf("Ascended to Height: %.2f meters\n", drone->z_position);
}

void descend(Drone *drone) {
    if (drone->z_position > 0) {
        drone->z_position--;
        printf("Descended to Height: %.2f meters\n", drone->z_position);
    } else {
        printf("Drone is already at ground level!\n");
    }
}

int main() {
    Drone my_drone;
    initialize_drone(&my_drone);

    float time_step = 1.0; // time step in seconds for each update

    char command;
    printf("Drone Control Program\n");
    printf("Commands:\n");
    printf("i: Increase Speed\n");
    printf("d: Decrease Speed\n");
    printf("l: Turn Left\n");
    printf("r: Turn Right\n");
    printf("a: Ascend\n");
    printf("s: Descend\n");
    printf("m: Move Forward\n");
    printf("q: Quit\n");

    while (1) {
        printf("Enter command: ");
        scanf(" %c", &command);

        switch(command) {
            case 'i':
                increase_speed(&my_drone);
                break;
            case 'd':
                decrease_speed(&my_drone);
                break;
            case 'l':
                turn_left(&my_drone);
                break;
            case 'r':
                turn_right(&my_drone);
                break;
            case 'a':
                ascend(&my_drone);
                break;
            case 's':
                descend(&my_drone);
                break;
            case 'm':
                update_position(&my_drone, time_step);
                break;
            case 'q':
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid command!\n");
        }

        sleep(1); // pause for a second before the next command
    }
    
    return 0;
}