//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define PI 3.14159265358979323846
#define WHEEL_BASE 0.25
#define WHEEL_DIAMETER 0.1
#define WHEEL_CIRCLE 2*PI*WHEEL_DIAMETER
#define MOTOR_SPEED 100
#define SENSOR_SAMPLES 10

typedef struct {
    float x, y, theta;
} robot_t;

void init_robot(robot_t *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

void move_robot(robot_t *robot, float dx, float dy, float dtheta) {
    robot->x += dx * cos(robot->theta);
    robot->y += dy * sin(robot->theta);
    robot->theta += dtheta;
}

void sense_robot(robot_t *robot, float *distances, int num_sensors) {
    float angle_increment = 2*PI / num_sensors;
    for (int i = 0; i < num_sensors; i++) {
        float angle = i * angle_increment + robot->theta;
        distances[i] = sqrt(robot->x*robot->x + robot->y*robot->y) - WHEEL_BASE/2 + WHEEL_DIAMETER/2*cos(angle);
    }
}

int main() {
    srand(time(NULL));
    robot_t robot;
    init_robot(&robot);
    float distances[8];
    int num_sensors = 8;
    while (1) {
        move_robot(&robot, 0, 0, 0.1);
        sense_robot(&robot, distances, num_sensors);
        for (int i = 0; i < num_sensors; i++) {
            printf("Sensor %d: %.2f\n", i+1, distances[i]);
        }
        printf("\n");
    }
    return 0;
}