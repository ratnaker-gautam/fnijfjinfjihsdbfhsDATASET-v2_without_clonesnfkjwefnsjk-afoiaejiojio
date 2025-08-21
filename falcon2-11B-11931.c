//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int x = 0;
    int y = 0;
    int speed = 0;
    int turns = 0;
    int dist = 0;
    int target_x = 0;
    int target_y = 0;

    printf("Enter the initial position of the vehicle (x, y): ");
    scanf("%d,%d", &x, &y);

    printf("Enter the initial speed of the vehicle: ");
    scanf("%d", &speed);

    printf("Enter the initial direction of the vehicle (0 for straight, 1 for left, 2 for right): ");
    scanf("%d", &turns);

    printf("Enter the target position of the vehicle (x, y): ");
    scanf("%d,%d", &target_x, &target_y);

    printf("Enter the distance to be traveled: ");
    scanf("%d", &dist);

    int angle = atan2(target_y - y, target_x - x);

    int steps = dist / speed;

    printf("Steps: %d\n", steps);

    for (int i = 0; i < steps; i++) {
        if (turns == 0) {
            x += speed;
            y += speed * cos(angle);
        } else if (turns == 1) {
            x += speed * cos(angle);
            y += speed * sin(angle);
        } else {
            x += speed * cos(angle + M_PI);
            y += speed * sin(angle + M_PI);
        }

        angle += speed / dist;
    }

    printf("Final position: (%d, %d)\n", x, y);

    return 0;
}