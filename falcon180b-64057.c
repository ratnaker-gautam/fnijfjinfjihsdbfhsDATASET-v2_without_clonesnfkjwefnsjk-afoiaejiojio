//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define RADIUS 50
#define WHEEL_BASE 80
#define WHEEL_RADIUS 25
#define MOTOR_SPEED 100
#define ENCODER_TICKS_PER_REVOLUTION 48
#define ENCODER_RESOLUTION 0.08789

void move_forward(int distance);
void turn_left(int angle);
void turn_right(int angle);
void stop();

int main() {
    srand(time(NULL));
    int x = rand() % 1000;
    int y = rand() % 1000;
    int theta = rand() % 360;

    printf("Starting position: (%d, %d), theta = %d degrees\n", x, y, theta);

    move_forward(200);
    turn_left(90);
    move_forward(200);
    turn_right(90);
    move_forward(200);
    turn_left(90);
    move_forward(200);

    stop();

    return 0;
}

void move_forward(int distance) {
    printf("Moving forward %d units...\n", distance);
    for (int i = 0; i < distance; i++) {
        double wheel_angle = (double)i / distance * 360;
        double wheel_distance = distance / (2 * PI * WHEEL_RADIUS);
        int encoder_ticks = (int)(wheel_distance * ENCODER_TICKS_PER_REVOLUTION);
        printf("Wheel angle: %lf degrees, encoder ticks: %d\n", wheel_angle, encoder_ticks);
    }
}

void turn_left(int angle) {
    printf("Turning left %d degrees...\n", angle);
    double wheel_angle = (double)angle / 180 * PI;
    double wheel_distance = WHEEL_BASE / (2 * PI * WHEEL_RADIUS);
    int encoder_ticks = (int)(wheel_distance * ENCODER_TICKS_PER_REVOLUTION);
    printf("Wheel angle: %lf degrees, encoder ticks: %d\n", wheel_angle, encoder_ticks);
}

void turn_right(int angle) {
    printf("Turning right %d degrees...\n", angle);
    double wheel_angle = (double)angle / 180 * PI;
    double wheel_distance = WHEEL_BASE / (2 * PI * WHEEL_RADIUS);
    int encoder_ticks = (int)(wheel_distance * ENCODER_TICKS_PER_REVOLUTION);
    printf("Wheel angle: %lf degrees, encoder ticks: %d\n", wheel_angle, encoder_ticks);
}

void stop() {
    printf("Stopping...\n");
}