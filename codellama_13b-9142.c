//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PI 3.14159265358979323846
#define RAD_TO_DEG 180.0/PI
#define DEG_TO_RAD PI/180.0

typedef struct {
    double x;
    double y;
    double z;
} Position;

typedef struct {
    double x;
    double y;
    double z;
} Orientation;

typedef struct {
    Position position;
    Orientation orientation;
} RobotState;

RobotState state;

void move_forward(double distance) {
    double x = state.position.x + distance * cos(state.orientation.z * DEG_TO_RAD);
    double y = state.position.y + distance * sin(state.orientation.z * DEG_TO_RAD);
    state.position.x = x;
    state.position.y = y;
}

void move_backward(double distance) {
    double x = state.position.x - distance * cos(state.orientation.z * DEG_TO_RAD);
    double y = state.position.y - distance * sin(state.orientation.z * DEG_TO_RAD);
    state.position.x = x;
    state.position.y = y;
}

void turn_left(double degrees) {
    double new_orientation = state.orientation.z - degrees;
    if (new_orientation < 0) {
        new_orientation += 360;
    }
    state.orientation.z = new_orientation;
}

void turn_right(double degrees) {
    double new_orientation = state.orientation.z + degrees;
    if (new_orientation >= 360) {
        new_orientation -= 360;
    }
    state.orientation.z = new_orientation;
}

void update_position(double distance, double degrees) {
    double x = state.position.x + distance * cos(degrees * DEG_TO_RAD);
    double y = state.position.y + distance * sin(degrees * DEG_TO_RAD);
    state.position.x = x;
    state.position.y = y;
}

int main(int argc, char *argv[]) {
    state.position.x = 0;
    state.position.y = 0;
    state.position.z = 0;
    state.orientation.x = 0;
    state.orientation.y = 0;
    state.orientation.z = 0;

    move_forward(10);
    move_backward(5);
    turn_left(90);
    move_forward(10);
    turn_right(45);
    update_position(10, 30);

    printf("Final position: (%f, %f, %f)\n", state.position.x, state.position.y, state.position.z);
    printf("Final orientation: (%f, %f, %f)\n", state.orientation.x, state.orientation.y, state.orientation.z);

    return 0;
}