//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_MOTORS 4
#define MAX_SPEED 255

// Motor control structure
typedef struct {
    int motor_num;
    int speed;
} MotorControl;

// Function prototypes
void *motor_control(void *arg);

int main() {
    pthread_t threads[NUM_MOTORS];

    // Initialize motor control structures
    MotorControl motors[NUM_MOTORS] = {
        {0, 0},
        {1, 0},
        {2, 0},
        {3, 0}
    };

    // Start motor control threads
    for (int i = 0; i < NUM_MOTORS; i++) {
        pthread_create(&threads[i], NULL, motor_control, &motors[i]);
    }

    // Wait for motor control threads to finish
    for (int i = 0; i < NUM_MOTORS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Motor control thread function
void *motor_control(void *arg) {
    MotorControl *motor = arg;

    // Set initial motor speed
    motor->speed = 0;

    // Infinite loop to control motor
    while (1) {
        // Increase motor speed
        motor->speed++;

        // Wait for a short period of time
        usleep(100000);

        // Check if motor speed has reached maximum
        if (motor->speed == MAX_SPEED) {
            // Reset motor speed to zero
            motor->speed = 0;
        }
    }

    return NULL;
}