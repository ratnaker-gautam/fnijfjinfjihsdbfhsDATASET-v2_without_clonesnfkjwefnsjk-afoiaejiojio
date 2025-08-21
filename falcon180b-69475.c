//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN 100
#define MIN_TURN -100
#define MAX_DISTANCE 1000

typedef struct {
    int speed;
    int turn;
    int distance;
} remote_control_t;

void remote_control_init(remote_control_t* remote_control) {
    remote_control->speed = 0;
    remote_control->turn = 0;
    remote_control->distance = 0;
}

void remote_control_set_speed(remote_control_t* remote_control, int speed) {
    if (speed >= MIN_SPEED && speed <= MAX_SPEED) {
        remote_control->speed = speed;
    } else {
        printf("Invalid speed\n");
    }
}

void remote_control_set_turn(remote_control_t* remote_control, int turn) {
    if (turn >= MIN_TURN && turn <= MAX_TURN) {
        remote_control->turn = turn;
    } else {
        printf("Invalid turn\n");
    }
}

void remote_control_set_distance(remote_control_t* remote_control, int distance) {
    if (distance >= 0 && distance <= MAX_DISTANCE) {
        remote_control->distance = distance;
    } else {
        printf("Invalid distance\n");
    }
}

void remote_control_move(remote_control_t* remote_control) {
    printf("Moving with speed %d, turn %d, distance %d\n", remote_control->speed, remote_control->turn, remote_control->distance);
}

int main() {
    remote_control_t remote_control;
    remote_control_init(&remote_control);
    remote_control_set_speed(&remote_control, 50);
    remote_control_set_turn(&remote_control, 90);
    remote_control_set_distance(&remote_control, 100);
    remote_control_move(&remote_control);
    return 0;
}