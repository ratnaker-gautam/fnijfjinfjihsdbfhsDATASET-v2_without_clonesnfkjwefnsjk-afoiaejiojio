//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 45

typedef struct RemoteControlVehicle {
    int x, y;
    int direction;
    int speed;
} RemoteControlVehicle;

RemoteControlVehicle rc_vehicle;

void update_vehicle_position(void) {
    switch (rc_vehicle.direction) {
        case 0:
            rc_vehicle.x++;
            break;
        case 1:
            rc_vehicle.y++;
            break;
        case 2:
            rc_vehicle.x--;
            break;
        case 3:
            rc_vehicle.y--;
            break;
    }
}

void handle_vehicle_movement(void) {
    update_vehicle_position();
    printf("Vehicle position: (%d, %d)\n", rc_vehicle.x, rc_vehicle.y);
}

void change_direction(int new_direction) {
    rc_vehicle.direction = new_direction;
}

void accelerate(int new_speed) {
    if (new_speed > MAX_SPEED) {
        rc_vehicle.speed = MAX_SPEED;
    } else {
        rc_vehicle.speed = new_speed;
    }
}

int main(void) {
    // Initialize the vehicle
    rc_vehicle.x = 0;
    rc_vehicle.y = 0;
    rc_vehicle.direction = 0;
    rc_vehicle.speed = 0;

    // Simulate remote control commands
    change_direction(2);
    accelerate(5);
    handle_vehicle_movement();
    change_direction(3);
    accelerate(2);
    handle_vehicle_movement();

    return 0;
}