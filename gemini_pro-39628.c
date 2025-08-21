//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROBOT_NUM_JOINTS 6
#define ROBOT_MAX_VELOCITY 10 // rad/s
#define ROBOT_MAX_ACCELERATION 10 // rad/s^2
#define ROBOT_MAX_DECELERATION 10 // rad/s^2

typedef struct {
    double position[ROBOT_NUM_JOINTS];
    double velocity[ROBOT_NUM_JOINTS];
    double acceleration[ROBOT_NUM_JOINTS];
} RobotState;

void robot_update_state(RobotState *state, double dt) {
    for (int i = 0; i < ROBOT_NUM_JOINTS; i++) {
        state->position[i] += state->velocity[i] * dt;
        state->velocity[i] += state->acceleration[i] * dt;
        state->acceleration[i] = 0;
    }
}

void robot_move_to_position(RobotState *state, double target_position[], double max_velocity, double max_acceleration, double max_deceleration, double dt) {
    double error[ROBOT_NUM_JOINTS];
    double error_dot[ROBOT_NUM_JOINTS];
    double error_ddot[ROBOT_NUM_JOINTS];

    for (int i = 0; i < ROBOT_NUM_JOINTS; i++) {
        error[i] = target_position[i] - state->position[i];
        error_dot[i] = 0;
        error_ddot[i] = 0;
    }

    double max_error = 0;
    for (int i = 0; i < ROBOT_NUM_JOINTS; i++) {
        if (fabs(error[i]) > max_error) {
            max_error = fabs(error[i]);
        }
    }

    if (max_error < 0.001) {
        return;
    }

    double max_velocity_squared = max_velocity * max_velocity;
    double max_acceleration_squared = max_acceleration * max_acceleration;
    double max_deceleration_squared = max_deceleration * max_deceleration;

    for (int i = 0; i < ROBOT_NUM_JOINTS; i++) {
        double error_dot_squared = error_dot[i] * error_dot[i];
        double error_ddot_squared = error_ddot[i] * error_ddot[i];

        if (error_dot_squared < max_velocity_squared) {
            state->acceleration[i] = error_ddot[i] * max_acceleration_squared / error_dot_squared;
        } else if (error_ddot_squared < max_deceleration_squared) {
            state->acceleration[i] = -error_dot[i] * max_deceleration_squared / error_ddot_squared;
        } else {
            state->acceleration[i] = 0;
        }
    }

    robot_update_state(state, dt);
}

int main() {
    RobotState state;
    for (int i = 0; i < ROBOT_NUM_JOINTS; i++) {
        state.position[i] = 0;
        state.velocity[i] = 0;
        state.acceleration[i] = 0;
    }

    double target_position[] = {1, 2, 3, 4, 5, 6};
    robot_move_to_position(&state, target_position, ROBOT_MAX_VELOCITY, ROBOT_MAX_ACCELERATION, ROBOT_MAX_DECELERATION, 0.01);

    return 0;
}