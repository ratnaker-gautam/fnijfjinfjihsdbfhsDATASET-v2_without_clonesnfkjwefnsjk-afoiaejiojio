//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define MAX_SPEED 100
#define MAX_STEERING 45
#define MAX_DISTANCE 1000

struct rc_car {
    int speed;
    int steering;
    int distance;
};

void init_rc_car(struct rc_car *car) {
    car->speed = 0;
    car->steering = 0;
    car->distance = 0;
}

void print_rc_car_status(struct rc_car *car) {
    printf("Speed: %d\n", car->speed);
    printf("Steering: %d\n", car->steering);
    printf("Distance: %d\n", car->distance);
}

void set_speed(struct rc_car *car, int speed) {
    if (speed < 0) {
        speed = 0;
    } else if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
    }
    car->speed = speed;
}

void set_steering(struct rc_car *car, int steering) {
    if (steering < -MAX_STEERING) {
        steering = -MAX_STEERING;
    } else if (steering > MAX_STEERING) {
        steering = MAX_STEERING;
    }
    car->steering = steering;
}

void update_rc_car(struct rc_car *car) {
    car->distance += car->speed;
    if (car->steering != 0) {
        car->steering = car->steering / 2;
    }
}

int main(void) {
    struct rc_car car;
    init_rc_car(&car);

    int ch;
    while ((ch = getchar()) != 'q') {
        switch (ch) {
            case 'w':
                set_speed(&car, car.speed + 10);
                break;
            case 's':
                set_speed(&car, car.speed - 10);
                break;
            case 'a':
                set_steering(&car, car.steering - 5);
                break;
            case 'd':
                set_steering(&car, car.steering + 5);
                break;
        }

        update_rc_car(&car);
        print_rc_car_status(&car);
    }

    return 0;
}