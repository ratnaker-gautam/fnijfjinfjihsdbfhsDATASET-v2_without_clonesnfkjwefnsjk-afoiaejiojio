//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

int main() {
    int x, y, angle, speed, turn, turn_speed, sensor_value, i;
    double distance;

    srand(time(NULL));

    printf("Enter starting position (x,y): ");
    scanf("%d %d", &x, &y);

    printf("Enter angle of movement: ");
    scanf("%d", &angle);

    printf("Enter speed of movement: ");
    scanf("%d", &speed);

    printf("Enter sensor value: ");
    scanf("%d", &sensor_value);

    printf("Enter number of turns: ");
    scanf("%d", &turn);

    printf("Enter turn speed: ");
    scanf("%d", &turn_speed);

    for (i = 0; i < turn; i++) {
        turn_speed = (turn_speed >= 0)? turn_speed : turn_speed * -1;
        angle = (angle >= 360)? angle - 360 : angle;
        angle += turn_speed;
        x += cos(angle * PI / 180) * speed;
        y += sin(angle * PI / 180) * speed;
        printf("Turn %d: (%.2f, %.2f)\n", i + 1, x, y);
        if (x == 0 && y == 0) {
            printf("Robot has reached the center of the circle.\n");
            break;
        }
    }

    while (1) {
        printf("Enter sensor value: ");
        scanf("%d", &sensor_value);

        if (sensor_value == 1) {
            printf("Obstacle detected. Turning 90 degrees.\n");
            angle = (angle >= 360)? angle - 360 : angle;
            angle += 90;
            x += cos(angle * PI / 180) * speed;
            y += sin(angle * PI / 180) * speed;
            printf("(%.2f, %.2f)\n", x, y);
        } else {
            printf("No obstacle detected. Moving forward.\n");
            distance = sqrt(pow(x, 2) + pow(y, 2));
            if (distance >= 100) {
                printf("Destination reached.\n");
                break;
            }
            x += cos(angle * PI / 180) * speed;
            y += sin(angle * PI / 180) * speed;
            printf("(%.2f, %.2f)\n", x, y);
        }
    }

    return 0;
}