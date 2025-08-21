//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define WHEEL_BASE 0.3
#define MAX_SPEED 2.0
#define MAX_TORQUE 5.0
#define TIME_STEP 0.01

typedef struct {
    double x, y, theta;
    double v, omega;
} Vehicle;

void update_vehicle(Vehicle* v) {
    double Fx = 0.0, Fy = 0.0, Mz = 0.0;

    double Lf = v->x + WHEEL_BASE * cos(v->theta);
    double Rf = v->x + WHEEL_BASE * sin(v->theta);
    double Lr = v->x - WHEEL_BASE * cos(v->theta);
    double Rr = v->x - WHEEL_BASE * sin(v->theta);

    double Cf = cos(v->theta);
    double Cr = cos(v->theta + PI);

    double slip_angle = atan2(v->omega - (v->v * Cf), 1.0 - (v->v * Cf));

    double Ff = MAX_TORQUE * slip_angle;
    double Fr = MAX_TORQUE * slip_angle;

    Fx += (Ff + Fr) * cos(v->theta);
    Fy += (Ff + Fr) * sin(v->theta);
    Mz += (Ff - Fr) * WHEEL_RADIUS;

    v->v += Fx * TIME_STEP;
    v->omega += Mz * TIME_STEP;
    v->x += v->v * cos(v->theta) * TIME_STEP;
    v->y += v->v * sin(v->theta) * TIME_STEP;
    v->theta += v->omega * TIME_STEP;
}

int main() {
    srand(time(NULL));

    Vehicle v;
    v.x = 0.0;
    v.y = 0.0;
    v.theta = rand() % 360;
    v.v = 0.0;
    v.omega = 0.0;

    double steering_angle = 0.0;
    double throttle = 0.0;

    while (1) {
        update_vehicle(&v);

        printf("X: %.2f, Y: %.2f, Theta: %.2f, V: %.2f, Omega: %.2f\n", v.x, v.y, v.theta, v.v, v.omega);

        if (v.v > MAX_SPEED) {
            throttle = 0.0;
        } else if (v.v < -MAX_SPEED) {
            throttle = 1.0;
        } else {
            throttle = 0.5;
        }

        if (v.omega > 0.0) {
            steering_angle = rand() % 90 - 45;
        } else if (v.omega < 0.0) {
            steering_angle = rand() % 90 + 45;
        } else {
            steering_angle = 0.0;
        }

        v.v += throttle * MAX_SPEED * TIME_STEP;
        v.omega += steering_angle * MAX_TORQUE * TIME_STEP;

        usleep(100000);
    }

    return 0;
}