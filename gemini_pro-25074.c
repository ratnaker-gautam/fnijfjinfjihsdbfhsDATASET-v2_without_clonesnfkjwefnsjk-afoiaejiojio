//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Romeo and Juliet style
#define RC romeo
#define V juliet

typedef struct {
    double x, y, theta;
} Pose;

typedef struct {
    double v, w;
} Speed;

typedef struct {
    Pose pose;
    Speed speed;
} RC_State;

void init_RC(RC_State *rc) {
    rc->pose.x = 0.0;
    rc->pose.y = 0.0;
    rc->pose.theta = 0.0;
    rc->speed.v = 0.0;
    rc->speed.w = 0.0;
}

void update_RC(RC_State *rc, double dt) {
    rc->pose.x += rc->speed.v * dt * cos(rc->pose.theta);
    rc->pose.y += rc->speed.v * dt * sin(rc->pose.theta);
    rc->pose.theta += rc->speed.w * dt;
}

void set_speed(RC_State *rc, double v, double w) {
    rc->speed.v = v;
    rc->speed.w = w;
}

int main() {
    // Initialize the RC
    RC_State rc;
    init_RC(&rc);

    // Set the speed
    set_speed(&rc, 1.0, 0.0);

    // Update the RC
    double dt = 0.01;
    for (int i = 0; i < 1000; i++) {
        update_RC(&rc, dt);
    }

    // Print the final pose
    printf("Final pose: (%.2f, %.2f, %.2f)\n", rc.pose.x, rc.pose.y, rc.pose.theta);

    return 0;
}