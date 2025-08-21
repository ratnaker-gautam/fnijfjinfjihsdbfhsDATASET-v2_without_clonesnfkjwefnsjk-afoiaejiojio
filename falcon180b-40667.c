//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float roll, pitch, yaw;
} EulerAngles;

typedef struct {
    float forward, backward, left, right;
} Throttle;

void init() {
    printf("Initializing drone...\n");
}

void takeoff() {
    printf("Taking off...\n");
}

void land() {
    printf("Landing...\n");
}

void move(Throttle throttle) {
    printf("Moving %+4.2f m/s forward, %+4.2f m/s backward, %+4.2f m/s left, %+4.2f m/s right...\n", throttle.forward, throttle.backward, throttle.left, throttle.right);
}

void turn(EulerAngles eulerAngles) {
    printf("Turning %+4.2f degrees roll, %+4.2f degrees pitch, %+4.2f degrees yaw...\n", eulerAngles.roll, eulerAngles.pitch, eulerAngles.yaw);
}

void fly(Vector position, Vector velocity, float altitude) {
    printf("Flying at %+4.2f m altitude, %+4.2f m/s forward velocity...\n", altitude, velocity.z);
}

int main() {
    init();
    takeoff();
    move((Throttle){1.0, 0.0, 0.0, 0.0});
    turn((EulerAngles){0.0, 0.0, 45.0});
    fly((Vector){0.0, 0.0, 10.0}, (Vector){0.0, 0.0, 1.0}, 0.0);
    land();
    return 0;
}