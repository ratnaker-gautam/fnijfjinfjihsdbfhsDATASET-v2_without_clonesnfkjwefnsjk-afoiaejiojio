//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: romantic
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Car {
    int x;
    int y;
    int heading;
    int speed;
} Car;

Car car;

void move_car(int direction, int distance) {
    switch (direction) {
        case 0:
            car.x++;
            break;
        case 1:
            car.x--;
            break;
        case 2:
            car.y++;
            break;
        case 3:
            car.y--;
            break;
    }

    car.speed = distance;
}

void turn_car(int angle) {
    car.heading += angle;

    if (car.heading > MAX_TURN) {
        car.heading = MAX_TURN;
    } else if (car.heading < 0) {
        car.heading = 0;
    }
}

int main() {
    srand(time(NULL));

    car.x = 0;
    car.y = 0;
    car.heading = 0;
    car.speed = 0;

    move_car(0, 5);
    turn_car(45);
    move_car(1, 3);
    turn_car(-30);
    move_car(2, 2);

    printf("Car position: (%d, %d)\n", car.x, car.y);
    printf("Car heading: %d\n", car.heading);

    return 0;
}