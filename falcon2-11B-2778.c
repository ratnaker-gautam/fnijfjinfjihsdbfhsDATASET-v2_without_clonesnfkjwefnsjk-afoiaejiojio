//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int car_x, car_y;
    int speed = 10;

    car_x = 0;
    car_y = 0;

    srand(time(0));

    printf("Remote Control Car Simulation\n");
    printf("----------------------------------\n");
    printf("Current position: (%d,%d)\n", car_x, car_y);
    printf("Speed: %d\n", speed);

    while (1) {
        int dir = rand() % 4; // Direction: 0 - right, 1 - left, 2 - up, 3 - down
        int dist = rand() % 10 + 1; // Distance: 1 - 10

        switch (dir) {
            case 0:
                car_x += dist;
                break;
            case 1:
                car_x -= dist;
                break;
            case 2:
                car_y += dist;
                break;
            case 3:
                car_y -= dist;
                break;
        }

        printf("Direction: %d\n", dir);
        printf("Distance: %d\n", dist);
        printf("New position: (%d,%d)\n", car_x, car_y);
        printf("----------------------------------\n");
        printf("\n");

        speed += rand() % 2 - 1; // Speed increases or decreases randomly

        if (speed < 1)
            speed = 1;
        else if (speed > 10)
            speed = 10;

        printf("Speed: %d\n", speed);
    }
}