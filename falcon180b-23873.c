//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define ROBOT_RADIUS 0.2
#define ROBOT_SPEED 0.1

int main() {
    srand(time(NULL));

    int x = rand() % 100;
    int y = rand() % 100;

    int dx = rand() % 5 - 2;
    int dy = rand() % 5 - 2;

    double angle = 2 * PI * (double)rand() / RAND_MAX;

    int steps = 0;

    while (1) {
        printf("Step %d:\n", steps++);
        printf("Position: (%d, %d)\n", x, y);
        printf("Direction: %lf degrees\n", angle * 180 / PI);

        double new_x = x + ROBOT_SPEED * cos(angle);
        double new_y = y + ROBOT_SPEED * sin(angle);

        if (new_x < 0 || new_x >= 100 || new_y < 0 || new_y >= 100) {
            printf("Robot has reached the edge of the room.\n");
            break;
        }

        x = new_x;
        y = new_y;

        angle += dx * ROBOT_SPEED * 0.1;
        if (angle < 0) {
            angle += 2 * PI;
        } else if (angle > 2 * PI) {
            angle -= 2 * PI;
        }

        dx += dy * ROBOT_SPEED * 0.1;
        if (dx < -2) {
            dx = -2;
        } else if (dx > 2) {
            dx = 2;
        }

        dy += (dx - 1) * ROBOT_SPEED * 0.1;
        if (dy < -2) {
            dy = -2;
        } else if (dy > 2) {
            dy = 2;
        }

        usleep(100000);
    }

    return 0;
}