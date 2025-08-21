//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    float x;
    float y;
    float theta;
    float vx;
    float vy;
    float a;
    float lf;
    float rf;
} car_t;

car_t car;

void move_forward(float distance) {
    car.vx = distance;
    car.a = 0.0;
}

void move_backward(float distance) {
    car.vx = -distance;
    car.a = 0.0;
}

void turn_left(float angle) {
    car.a = -angle;
    car.vx = 0.0;
}

void turn_right(float angle) {
    car.a = angle;
    car.vx = 0.0;
}

void steer(float angle) {
    if (angle > 0) {
        turn_right(angle);
    } else {
        turn_left(-angle);
    }
}

void accelerate(float distance) {
    car.vx += distance;
}

void brake(float distance) {
    car.vx -= distance;
}

void reset() {
    car.x = 0.0;
    car.y = 0.0;
    car.theta = 0.0;
    car.vx = 0.0;
    car.vy = 0.0;
    car.a = 0.0;
    car.lf = 0.0;
    car.rf = 0.0;
}

void print_car_state() {
    printf("x: %f\n", car.x);
    printf("y: %f\n", car.y);
    printf("theta: %f\n", car.theta);
    printf("vx: %f\n", car.vx);
    printf("vy: %f\n", car.vy);
    printf("a: %f\n", car.a);
    printf("lf: %f\n", car.lf);
    printf("rf: %f\n", car.rf);
}

int main() {
    car.x = 0.0;
    car.y = 0.0;
    car.theta = 0.0;
    car.vx = 0.0;
    car.vy = 0.0;
    car.a = 0.0;
    car.lf = 0.0;
    car.rf = 0.0;

    reset();

    move_forward(5.0);
    move_backward(2.0);
    turn_right(1.5);
    accelerate(1.0);
    reset();
    print_car_state();

    move_forward(5.0);
    move_backward(2.0);
    turn_left(1.5);
    accelerate(1.0);
    reset();
    print_car_state();

    move_forward(5.0);
    move_backward(2.0);
    steer(1.5);
    brake(1.0);
    reset();
    print_car_state();

    return 0;
}