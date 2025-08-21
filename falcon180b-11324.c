//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the variables
double x, y, vx, vy, ax, ay, dt, t;

// Define the functions
void init() {
    srand(time(NULL));
    x = 0;
    y = 0;
    vx = 0;
    vy = 0;
    ax = 0;
    ay = 0;
    dt = 0.01;
    t = 0;
}

void update() {
    x += vx * dt;
    y += vy * dt;
    vx += ax * dt;
    vy += ay * dt;
    t += dt;
}

void display() {
    printf("x: %lf\ny: %lf\nvx: %lf\nvy: %lf\n", x, y, vx, vy);
}

void gravity() {
    ax = 0;
    ay = -9.8;
}

void airResistance() {
    double c = 0.2;
    double m = 1;
    double v = sqrt(vx*vx + vy*vy);
    ax = -c * v * vx;
    ay = -c * v * vy;
}

int main() {
    init();
    while(1) {
        display();
        gravity();
        airResistance();
        update();
    }
    return 0;
}