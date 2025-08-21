//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Define the remote control vehicle
typedef struct {
    int speed;
    int direction;
    int battery;
} Vehicle;

// Initialize the remote control vehicle
Vehicle init_vehicle() {
    Vehicle v;
    v.speed = 0;
    v.direction = 0;
    v.battery = 100;
    return v;
}

// Move the remote control vehicle
void move_vehicle(Vehicle* v, int speed, int direction) {
    v->speed = speed;
    v->direction = direction;
    printf("The remote control vehicle is moving at %d km/h in the %s direction.\n", v->speed, v->direction == 1? "forward" : "backward");
}

// Turn the remote control vehicle
void turn_vehicle(Vehicle* v, int direction) {
    v->direction = direction;
    printf("The remote control vehicle turned %d degrees.\n", v->direction);
}

// Check the battery level of the remote control vehicle
void check_battery(Vehicle v) {
    if (v.battery < 10) {
        printf("The remote control vehicle's battery is low.\n");
    } else {
        printf("The remote control vehicle's battery level is %d%%.\n", v.battery);
    }
}

int main() {
    // Initialize the remote control vehicle
    Vehicle v = init_vehicle();

    // Move the remote control vehicle
    move_vehicle(&v, 20, 1);
    sleep(1);
    move_vehicle(&v, 30, -1);
    sleep(1);

    // Turn the remote control vehicle
    turn_vehicle(&v, 90);
    sleep(1);
    turn_vehicle(&v, -90);
    sleep(1);

    // Check the battery level of the remote control vehicle
    check_battery(v);

    return 0;
}