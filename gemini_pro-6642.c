//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

#define NUM_MOTORS                  4
#define MOTOR_MIN_POWER               0
#define MOTOR_MAX_POWER             100
#define DEFAULT_MOTOR_POWER          50

typedef enum {
    MOTOR_FORWARD,
    MOTOR_REVERSE,
    MOTOR_STOP
} motor_direction_t;

typedef struct {
    int power;
    motor_direction_t direction;
} motor_t;

typedef struct {
    motor_t motors[NUM_MOTORS];
} vehicle_t;

vehicle_t vehicle;

void init_vehicle() {
    int i;

    for (i = 0; i < NUM_MOTORS; i++) {
        vehicle.motors[i].power = DEFAULT_MOTOR_POWER;
        vehicle.motors[i].direction = MOTOR_STOP;
    }
}

void set_motor_power(int motor, int power) {
    if (motor < 0 || motor >= NUM_MOTORS) {
        return;
    }

    if (power < MOTOR_MIN_POWER || power > MOTOR_MAX_POWER) {
        return;
    }

    vehicle.motors[motor].power = power;
}

void set_motor_direction(int motor, motor_direction_t direction) {
    if (motor < 0 || motor >= NUM_MOTORS) {
        return;
    }

    vehicle.motors[motor].direction = direction;
}

void update_vehicle() {
    int i;

    for (i = 0; i < NUM_MOTORS; i++) {
        if (vehicle.motors[i].direction == MOTOR_FORWARD) {
            // TODO: Implement forward movement
        } else if (vehicle.motors[i].direction == MOTOR_REVERSE) {
            // TODO: Implement reverse movement
        } else if (vehicle.motors[i].direction == MOTOR_STOP) {
            // TODO: Implement stop movement
        }
    }
}

void display_vehicle() {
    int i;

    printf("Vehicle status:\n");
    for (i = 0; i < NUM_MOTORS; i++) {
        printf("Motor %d: power = %d, direction = %s\n", i, vehicle.motors[i].power, vehicle.motors[i].direction == MOTOR_FORWARD ? "forward" : (vehicle.motors[i].direction == MOTOR_REVERSE ? "reverse" : "stop"));
    }
}

void handle_input() {
    int c;

    while ((c = getchar()) != EOF) {
        switch (c) {
            case 'w':
                set_motor_direction(0, MOTOR_FORWARD);
                set_motor_direction(1, MOTOR_FORWARD);
                break;
            case 's':
                set_motor_direction(0, MOTOR_REVERSE);
                set_motor_direction(1, MOTOR_REVERSE);
                break;
            case 'a':
                set_motor_direction(0, MOTOR_REVERSE);
                set_motor_direction(1, MOTOR_FORWARD);
                break;
            case 'd':
                set_motor_direction(0, MOTOR_FORWARD);
                set_motor_direction(1, MOTOR_REVERSE);
                break;
            case 'q':
                exit(0);
                break;
        }
    }
}

int main() {
    init_vehicle();

    while (1) {
        update_vehicle();
        display_vehicle();
        handle_input();
    }

    return 0;
}