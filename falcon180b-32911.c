//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DRONE_SPEED_MIN 1
#define DRONE_SPEED_MAX 10
#define DRONE_PITCH_MIN -90
#define DRONE_PITCH_MAX 90
#define DRONE_ROLL_MIN -90
#define DRONE_ROLL_MAX 90
#define DRONE_YAW_MIN -180
#define DRONE_YAW_MAX 180

void drone_move(int speed) {
    printf("Drone is moving at a speed of %d\n", speed);
}

void drone_pitch(int pitch) {
    printf("Drone is pitching at a pitch of %d degrees\n", pitch);
}

void drone_roll(int roll) {
    printf("Drone is rolling at a roll of %d degrees\n", roll);
}

void drone_yaw(int yaw) {
    printf("Drone is yawing at a yaw of %d degrees\n", yaw);
}

int main() {
    srand(time(NULL));

    int speed = rand() % (DRONE_SPEED_MAX - DRONE_SPEED_MIN + 1) + DRONE_SPEED_MIN;
    int pitch = rand() % (DRONE_PITCH_MAX - DRONE_PITCH_MIN + 1) + DRONE_PITCH_MIN;
    int roll = rand() % (DRONE_ROLL_MAX - DRONE_ROLL_MIN + 1) + DRONE_ROLL_MIN;
    int yaw = rand() % (DRONE_YAW_MAX - DRONE_YAW_MIN + 1) + DRONE_YAW_MIN;

    printf("Let's fly the drone!\n");
    printf("Drone speed: %d\n", speed);
    printf("Drone pitch: %d degrees\n", pitch);
    printf("Drone roll: %d degrees\n", roll);
    printf("Drone yaw: %d degrees\n", yaw);

    drone_move(speed);
    drone_pitch(pitch);
    drone_roll(roll);
    drone_yaw(yaw);

    return 0;
}