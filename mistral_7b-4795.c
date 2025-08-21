//MISTRAL-7B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double pitch, yaw, roll;
} angles;

void randomizeAngles(angles *angle) {
    angle->pitch = (rand() / (double)RAND_MAX) * PI * 2;
    angle->yaw = (rand() / (double)RAND_MAX) * PI * 2;
    angle->roll = (rand() / (double)RAND_MAX) * PI;
}

void printAngles(angles angle) {
    printf("Pitch: %.2f degrees\n", angle.pitch * 180 / PI);
    printf("Yaw: %.2f degrees\n", angle.yaw * 180 / PI);
    printf("Roll: %.2f degrees\n", angle.roll * 180 / PI);
}

int main() {
    srand(time(NULL));
    angles current_angle, desired_angle;

    while (1) {
        randomizeAngles(&desired_angle);

        double pitch_change = desired_angle.pitch - current_angle.pitch;
        double yaw_change = desired_angle.yaw - current_angle.yaw;
        double roll_change = desired_angle.roll - current_angle.roll;

        double speed_pitch = 0.1;
        double speed_yaw = 0.2;
        double speed_roll = 0.05;

        double pitch_increment = pitch_change * speed_pitch;
        double yaw_increment = yaw_change * speed_yaw;
        double roll_increment = roll_change * speed_roll;

        current_angle.pitch += pitch_increment;
        current_angle.yaw += yaw_increment;
        current_angle.roll += roll_increment;

        if (fabs(pitch_change) > 0.1 || fabs(yaw_change) > 0.1 || fabs(roll_change) > 0.1) {
            printf("Moving to new angles:\n");
            printAngles(desired_angle);
        }

        usleep(100000);
    }

    return 0;
}