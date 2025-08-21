//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define UP_ARROW 'A'
#define DOWN_ARROW 'B'
#define LEFT_ARROW 'C'
#define RIGHT_ARROW 'D'
#define FORWARD 'E'
#define BACK 'F'
#define Y_ROTATE 'G'
#define X_ROTATE 'H'
#define Z_ROTATE 'I'
#define QUIT 'J'

int main() {
    int x = 0;
    int y = 0;
    int z = 0;
    int direction = 0;
    int yaw = 0;
    int up = 0;
    int down = 0;
    int left = 0;
    int right = 0;
    int forward = 0;
    int back = 0;
    int y_rotate = 0;
    int x_rotate = 0;
    int z_rotate = 0;
    int quit = 0;

    srand(time(0));

    while (1) {
        char key = getchar();

        switch (key) {
            case UP_ARROW:
                up = 1;
                break;
            case DOWN_ARROW:
                down = 1;
                break;
            case LEFT_ARROW:
                left = 1;
                break;
            case RIGHT_ARROW:
                right = 1;
                break;
            case FORWARD:
                forward = 1;
                break;
            case BACK:
                back = 1;
                break;
            case Y_ROTATE:
                y_rotate = 1;
                break;
            case X_ROTATE:
                x_rotate = 1;
                break;
            case Z_ROTATE:
                z_rotate = 1;
                break;
            case QUIT:
                quit = 1;
                break;
            default:
                break;
        }

        if (up) {
            x -= 1;
        } else if (down) {
            x += 1;
        }

        if (left) {
            y -= 1;
        } else if (right) {
            y += 1;
        }

        if (forward) {
            z += 1;
        } else if (back) {
            z -= 1;
        }

        if (y_rotate) {
            yaw += 1;
        } else if (x_rotate) {
            yaw -= 1;
        }

        if (z_rotate) {
            yaw += 1;
        } else if (y_rotate) {
            yaw -= 1;
        }

        if (quit) {
            break;
        }

        printf("X: %d, Y: %d, Z: %d, Yaw: %d\n", x, y, z, yaw);
    }

    return 0;
}