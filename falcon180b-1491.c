//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Vector {
    double x, y, z;
};

struct Robot {
    double theta, phi, psi;
    double vx, vy, vz;
    double ax, ay, az;
};

void init(struct Robot* robot) {
    robot->theta = 0;
    robot->phi = 0;
    robot->psi = 0;
    robot->vx = 0;
    robot->vy = 0;
    robot->vz = 0;
    robot->ax = 0;
    robot->ay = 0;
    robot->az = 0;
}

void move(struct Robot* robot, double dt) {
    double v = sqrt(robot->vx*robot->vx + robot->vy*robot->vy + robot->vz*robot->vz);
    double r = sqrt(robot->ax*robot->ax + robot->ay*robot->ay + robot->az*robot->az);
    double omega = v/r;
    double alpha = robot->ax/r;
    double beta = robot->ay/r;
    double gamma = robot->az/r;
    double dtheta = omega*dt;
    double dphi = -gamma*dtheta;
    double dpsi = beta*dtheta;
    robot->theta += dtheta;
    robot->phi += dphi;
    robot->psi += dpsi;
    robot->vx += robot->ax*dt;
    robot->vy += robot->ay*dt;
    robot->vz += robot->az*dt;
}

void rotate(struct Robot* robot, double theta, double phi, double psi) {
    robot->theta = theta;
    robot->phi = phi;
    robot->psi = psi;
}

void accelerate(struct Robot* robot, double ax, double ay, double az) {
    robot->ax = ax;
    robot->ay = ay;
    robot->az = az;
}

void main() {
    struct Robot robot;
    init(&robot);
    double dt = 0.01;
    for (int i = 0; i < 1000; i++) {
        double theta = 2*PI*i/1000;
        double r = 2*sin(theta);
        double v = 2*cos(theta);
        double ax = v*cos(theta);
        double ay = v*sin(theta);
        double az = 0;
        accelerate(&robot, ax, ay, az);
        move(&robot, dt);
        printf("%.2f %.2f %.2f\n", robot.theta, robot.phi, robot.psi);
    }
}