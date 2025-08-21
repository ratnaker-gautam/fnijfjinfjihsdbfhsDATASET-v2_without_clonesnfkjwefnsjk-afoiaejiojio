//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double x;
    double y;
    double theta;
} point;

typedef struct {
    point pos;
    point vel;
} state;

typedef struct {
    state current;
    state target;
} control;

int main() {
    srand(time(NULL));
    double dt = 0.1;

    state current, target;
    current.pos.x = 0;
    current.pos.y = 0;
    current.vel.x = 0;
    current.vel.y = 0;

    target.pos.x = 10;
    target.pos.y = 0;
    target.vel.x = 1;
    target.vel.y = 0;

    control ctrl;
    ctrl.current = current;
    ctrl.target = target;

    while (1) {
        control new_ctrl;
        new_ctrl.current = ctrl.current;
        new_ctrl.target = ctrl.target;

        double dx = new_ctrl.target.pos.x - new_ctrl.current.pos.x;
        double dy = new_ctrl.target.pos.y - new_ctrl.current.pos.y;

        new_ctrl.target.pos.x += dx * dt;
        new_ctrl.target.pos.y += dy * dt;

        new_ctrl.target.vel.x = dx / dt;
        new_ctrl.target.vel.y = dy / dt;

        double err_x = new_ctrl.target.pos.x - new_ctrl.current.pos.x;
        double err_y = new_ctrl.target.pos.y - new_ctrl.current.pos.y;

        double kp_x = 1.0;
        double kp_y = 1.0;

        new_ctrl.current.vel.x += kp_x * err_x;
        new_ctrl.current.vel.y += kp_y * err_y;

        if (new_ctrl.target.vel.x * new_ctrl.current.vel.x < 0 && new_ctrl.target.vel.y * new_ctrl.current.vel.y < 0) {
            printf("Collision!\n");
            break;
        }

        ctrl = new_ctrl;
    }

    return 0;
}