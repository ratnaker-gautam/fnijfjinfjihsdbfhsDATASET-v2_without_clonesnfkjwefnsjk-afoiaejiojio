//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

#define KEYCODE_UP 65
#define KEYCODE_DOWN 66
#define KEYCODE_LEFT 68
#define KEYCODE_RIGHT 67
#define KEYCODE_SPACE 32
#define KEYCODE_ESC 27

struct drone {
    int x, y, z;
    int pitch, roll, yaw;
};

void drone_init(struct drone *d) {
    d->x = d->y = d->z = 0;
    d->pitch = d->roll = d->yaw = 0;
}

void drone_move(struct drone *d, int dx, int dy, int dz) {
    d->x += dx;
    d->y += dy;
    d->z += dz;
}

void drone_rotate(struct drone *d, int dpitch, int droll, int dyaw) {
    d->pitch += dpitch;
    d->roll += droll;
    d->yaw += dyaw;
}

void drone_print(struct drone *d) {
    printf("Position: (%d, %d, %d)\n", d->x, d->y, d->z);
    printf("Rotation: (pitch=%d, roll=%d, yaw=%d)\n", d->pitch, d->roll, d->yaw);
}

int main(int argc, char **argv) {
    struct drone drone;
    struct termios old_term, new_term;

    // Initialize the drone
    drone_init(&drone);

    // Get the current terminal settings
    tcgetattr(0, &old_term);

    // Set up new terminal settings
    new_term = old_term;
    new_term.c_lflag &= ~(ICANON | ECHO);
    new_term.c_cc[VMIN] = 1;
    new_term.c_cc[VTIME] = 0;

    // Set the new terminal settings
    tcsetattr(0, TCSANOW, &new_term);

    // Main loop
    while (1) {
        int key = getchar();

        switch (key) {
            case KEYCODE_UP:
                drone_move(&drone, 0, 0, 1);
                break;
            case KEYCODE_DOWN:
                drone_move(&drone, 0, 0, -1);
                break;
            case KEYCODE_LEFT:
                drone_move(&drone, -1, 0, 0);
                break;
            case KEYCODE_RIGHT:
                drone_move(&drone, 1, 0, 0);
                break;
            case KEYCODE_SPACE:
                drone_move(&drone, 0, 1, 0);
                break;
            case KEYCODE_ESC:
                exit(0);
                break;
        }

        // Print the drone's state
        drone_print(&drone);
    }

    // Restore the old terminal settings
    tcsetattr(0, TCSANOW, &old_term);

    return 0;
}