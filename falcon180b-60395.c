//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_SENSORS 4
#define NUM_MOTORS 2

struct sensor {
    int x;
    int y;
    int value;
};

struct motor {
    int speed;
    int direction;
};

int main() {
    struct sensor sensors[NUM_SENSORS];
    struct motor motors[NUM_MOTORS];

    int i, j;

    // Initialize sensor values
    for (i = 0; i < NUM_SENSORS; i++) {
        sensors[i].x = rand() % 100;
        sensors[i].y = rand() % 100;
        sensors[i].value = rand() % 100;
    }

    // Initialize motor speeds and directions
    for (i = 0; i < NUM_MOTORS; i++) {
        motors[i].speed = 0;
        motors[i].direction = 0;
    }

    // Main loop
    while (1) {
        // Read sensor values
        for (i = 0; i < NUM_SENSORS; i++) {
            printf("Sensor %d: (%d, %d) = %d\n", i+1, sensors[i].x, sensors[i].y, sensors[i].value);
        }

        // Calculate motor speeds and directions based on sensor values
        for (i = 0; i < NUM_MOTORS; i++) {
            int left_sensor_value = sensors[(i-1+NUM_SENSORS)%NUM_SENSORS].value;
            int right_sensor_value = sensors[(i+1)%NUM_SENSORS].value;

            int left_motor_speed = (left_sensor_value - right_sensor_value) / 2;
            int right_motor_speed = (right_sensor_value - left_sensor_value) / 2;

            motors[i].speed = left_motor_speed + right_motor_speed;
            motors[i].direction = (left_motor_speed > right_motor_speed)? 1 : -1;
        }

        // Move the robot
        for (i = 0; i < NUM_MOTORS; i++) {
            printf("Motor %d: Speed = %d, Direction = %d\n", i+1, motors[i].speed, motors[i].direction);
        }

        for (i = 0; i < NUM_MOTORS; i++) {
            if (motors[i].direction == 1) {
                printf("Moving forward...\n");
            } else {
                printf("Moving backward...\n");
            }
        }

        usleep(100000); // Wait for 100ms
    }

    return 0;
}