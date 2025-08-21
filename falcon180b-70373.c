//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_BASE 0.3
#define WHEEL_DIAMETER 0.1
#define ENCODER_TICKS_PER_REVOLUTION 100
#define GEAR_RATIO 1
#define MOTOR_TICKS_PER_REVOLUTION (ENCODER_TICKS_PER_REVOLUTION * GEAR_RATIO)

typedef struct {
    double x, y, theta;
} Pose;

typedef struct {
    double v, omega;
} Velocity;

void drive(double v, double omega) {
    printf("Driving at %.2f m/s and %.2f rad/s\n", v, omega);
}

void turn(double omega) {
    printf("Turning at %.2f rad/s\n", omega);
}

Pose pose;
Velocity velocity;

void updatePose() {
    pose.x += cos(pose.theta) * velocity.v;
    pose.y += sin(pose.theta) * velocity.v;
    pose.theta += velocity.omega;
}

void main() {
    printf("Welcome to the peaceful robot movement control program\n");
    printf("Please enter the initial pose (x y theta): ");
    scanf("%lf %lf %lf", &pose.x, &pose.y, &pose.theta);

    printf("Please enter the initial velocity (v omega): ");
    scanf("%lf %lf", &velocity.v, &velocity.omega);

    while (1) {
        printf("Please enter the desired velocity (v omega): ");
        scanf("%lf %lf", &velocity.v, &velocity.omega);

        drive(velocity.v, velocity.omega);

        for (int i = 0; i < 10; i++) {
            updatePose();
            printf("Current pose: (%.2f, %.2f, %.2f)\n", pose.x, pose.y, pose.theta * 180 / PI);
        }
    }

    return 0;
}