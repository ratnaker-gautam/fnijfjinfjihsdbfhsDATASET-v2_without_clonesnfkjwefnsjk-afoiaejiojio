//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    float x, y, angle;
} vehicle;

typedef struct {
    int motor_left, motor_right;
    float angle_target;
} command;

vehicle car;
command remote_cmd;

void update_car() {
    float velocity = 5.0;
    float turn_rate = 0.1;

    car.x += velocity * cosf(car.angle);
    car.y += velocity * sinf(car.angle);

    car.angle += turn_rate * remote_cmd.angle_target * 0.1;
}

void print_car_state() {
    printf("Position: (%f, %f)\n", car.x, car.y);
    printf("Angle: %f\n", car.angle);
}

void process_command() {
    if (remote_cmd.motor_left < 0) {
        remote_cmd.motor_left = -remote_cmd.motor_left;
        car.angle -= 0.1;
    }
    if (remote_cmd.motor_right < 0) {
        remote_cmd.motor_right = -remote_cmd.motor_right;
        car.angle += 0.1;
    }

    remote_cmd.angle_target = 0.0;
}

int main() {
    srand(time(NULL));

    car.x = 0.0;
    car.y = 0.0;
    car.angle = 0.0;

    while (1) {
        remote_cmd.motor_left = rand() % 100 - 50;
        remote_cmd.motor_right = rand() % 100 - 50;

        remote_cmd.angle_target = (float) rand() / RAND_MAX * 2.0 - 1.0;

        update_car();
        process_command();
        print_car_state();

        usleep(100000); // Simulation delay of 100ms
    }

    return 0;
}