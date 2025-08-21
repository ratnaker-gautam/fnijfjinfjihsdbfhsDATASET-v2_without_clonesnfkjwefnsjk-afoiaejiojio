//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's possible states
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} robot_state_t;

// Define the robot's possible actions
typedef enum {
    MOVE_FORWARD,
    MOVE_BACKWARD,
    TURN_LEFT,
    TURN_RIGHT,
    NO_ACTION
} robot_action_t;

// Define the robot's sensor readings
typedef struct {
    int distance_to_obstacle; // in cm
    int angle_to_obstacle; // in degrees
} sensor_readings_t;

// Define the robot's state machine
typedef struct {
    robot_state_t state;
    sensor_readings_t sensor_readings;
    robot_action_t action;
} robot_state_machine_t;

// Initialize the robot's state machine
void init_robot_state_machine(robot_state_machine_t *robot) {
    robot->state = FORWARD;
    robot->sensor_readings.distance_to_obstacle = 100; // cm
    robot->sensor_readings.angle_to_obstacle = 0; // degrees
    robot->action = MOVE_FORWARD;
}

// Update the robot's state machine
void update_robot_state_machine(robot_state_machine_t *robot) {
    switch (robot->state) {
        case FORWARD:
            if (robot->sensor_readings.distance_to_obstacle < 50) { // cm
                robot->state = STOP;
                robot->action = NO_ACTION;
            } else {
                robot->action = MOVE_FORWARD;
            }
            break;
        case BACKWARD:
            if (robot->sensor_readings.distance_to_obstacle < 50) { // cm
                robot->state = STOP;
                robot->action = NO_ACTION;
            } else {
                robot->action = MOVE_BACKWARD;
            }
            break;
        case LEFT:
            if (robot->sensor_readings.angle_to_obstacle < -90) { // degrees
                robot->state = FORWARD;
                robot->action = MOVE_FORWARD;
            } else {
                robot->action = TURN_LEFT;
            }
            break;
        case RIGHT:
            if (robot->sensor_readings.angle_to_obstacle > 90) { // degrees
                robot->state = FORWARD;
                robot->action = MOVE_FORWARD;
            } else {
                robot->action = TURN_RIGHT;
            }
            break;
        case STOP:
            robot->action = NO_ACTION;
            break;
    }
}

// Execute the robot's action
void execute_robot_action(robot_state_machine_t *robot) {
    switch (robot->action) {
        case MOVE_FORWARD:
            printf("Moving forward.\n");
            break;
        case MOVE_BACKWARD:
            printf("Moving backward.\n");
            break;
        case TURN_LEFT:
            printf("Turning left.\n");
            break;
        case TURN_RIGHT:
            printf("Turning right.\n");
            break;
        case NO_ACTION:
            printf("No action.\n");
            break;
    }
}

// Simulate the robot's movement
void simulate_robot_movement(robot_state_machine_t *robot) {
    while (1) {
        // Update the robot's sensor readings
        robot->sensor_readings.distance_to_obstacle = rand() % 100; // cm
        robot->sensor_readings.angle_to_obstacle = rand() % 180 - 90; // degrees

        // Update the robot's state machine
        update_robot_state_machine(robot);

        // Execute the robot's action
        execute_robot_action(robot);

        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main() {
    // Initialize the robot's state machine
    robot_state_machine_t robot;
    init_robot_state_machine(&robot);

    // Simulate the robot's movement
    simulate_robot_movement(&robot);

    return 0;
}