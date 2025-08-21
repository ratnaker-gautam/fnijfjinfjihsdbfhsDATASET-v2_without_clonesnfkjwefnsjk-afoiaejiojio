//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int x, y, angle, speed, turn_speed;
    double distance;
    char direction;

    srand(time(NULL));
    angle = rand() % 360;
    speed = rand() % 10 + 1;
    turn_speed = rand() % 10 + 1;
    distance = rand() % 100 + 1;
    direction = rand() % 2? 'F' : 'B';

    printf("Starting position: (%d,%d)\n", x, y);
    printf("Initial angle: %d degrees\n", angle);
    printf("Initial speed: %d units/second\n", speed);
    printf("Initial turn speed: %d degrees/second\n", turn_speed);
    printf("Distance to travel: %d units\n", distance);
    printf("Direction of travel: %c\n", direction);

    while (distance > 0) {
        if (direction == 'F') {
            printf("Moving forward...\n");
            x += speed * cos(angle * PI / 180);
            y += speed * sin(angle * PI / 180);
        } else {
            printf("Moving backward...\n");
            x -= speed * cos(angle * PI / 180);
            y -= speed * sin(angle * PI / 180);
        }

        if (turn_speed!= 0) {
            if (turn_speed > 0) {
                angle += turn_speed;
            } else {
                angle -= turn_speed;
            }

            if (angle > 360) {
                angle -= 360;
            } else if (angle < 0) {
                angle += 360;
            }
        }

        distance -= speed;

        printf("Current position: (%d,%d)\n", x, y);
        printf("Current angle: %d degrees\n", angle);
        printf("Current speed: %d units/second\n", speed);
        printf("Current turn speed: %d degrees/second\n", turn_speed);
        printf("Distance left to travel: %d units\n", distance);
        printf("\n");

        if (distance <= 0) {
            break;
        }
    }

    return 0;
}