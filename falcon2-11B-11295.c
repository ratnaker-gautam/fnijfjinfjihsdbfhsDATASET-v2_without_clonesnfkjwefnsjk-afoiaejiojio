//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int drone_channel = 0;
    int up_button_pressed = 0;
    int down_button_pressed = 0;
    int left_button_pressed = 0;
    int right_button_pressed = 0;
    int yaw_left_button_pressed = 0;
    int yaw_right_button_pressed = 0;
    int roll_left_button_pressed = 0;
    int roll_right_button_pressed = 0;
    int pitch_left_button_pressed = 0;
    int pitch_right_button_pressed = 0;
    int thrust_button_pressed = 0;
    int throttle_button_pressed = 0;

    while (1) {
        drone_channel = read(0, &drone_channel, sizeof(int));

        if (drone_channel == 0) {
            continue;
        }

        up_button_pressed = read(0, &up_button_pressed, sizeof(int));
        down_button_pressed = read(0, &down_button_pressed, sizeof(int));
        left_button_pressed = read(0, &left_button_pressed, sizeof(int));
        right_button_pressed = read(0, &right_button_pressed, sizeof(int));
        yaw_left_button_pressed = read(0, &yaw_left_button_pressed, sizeof(int));
        yaw_right_button_pressed = read(0, &yaw_right_button_pressed, sizeof(int));
        roll_left_button_pressed = read(0, &roll_left_button_pressed, sizeof(int));
        roll_right_button_pressed = read(0, &roll_right_button_pressed, sizeof(int));
        pitch_left_button_pressed = read(0, &pitch_left_button_pressed, sizeof(int));
        pitch_right_button_pressed = read(0, &pitch_right_button_pressed, sizeof(int));
        thrust_button_pressed = read(0, &thrust_button_pressed, sizeof(int));
        throttle_button_pressed = read(0, &throttle_button_pressed, sizeof(int));

        if (up_button_pressed) {
            printf("Up button pressed\n");
        }

        if (down_button_pressed) {
            printf("Down button pressed\n");
        }

        if (left_button_pressed) {
            printf("Left button pressed\n");
        }

        if (right_button_pressed) {
            printf("Right button pressed\n");
        }

        if (yaw_left_button_pressed) {
            printf("Yaw left button pressed\n");
        }

        if (yaw_right_button_pressed) {
            printf("Yaw right button pressed\n");
        }

        if (roll_left_button_pressed) {
            printf("Roll left button pressed\n");
        }

        if (roll_right_button_pressed) {
            printf("Roll right button pressed\n");
        }

        if (pitch_left_button_pressed) {
            printf("Pitch left button pressed\n");
        }

        if (pitch_right_button_pressed) {
            printf("Pitch right button pressed\n");
        }

        if (thrust_button_pressed) {
            printf("Thrust button pressed\n");
        }

        if (throttle_button_pressed) {
            printf("Throttle button pressed\n");
        }
    }
}