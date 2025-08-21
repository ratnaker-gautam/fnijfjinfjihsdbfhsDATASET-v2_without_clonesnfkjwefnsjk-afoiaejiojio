//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653589793

struct car {
    double speed;
    double angle;
    double acceleration;
    double time;
};

struct car createCar(double speed, double angle, double acceleration, double time) {
    struct car car;
    car.speed = speed;
    car.angle = angle;
    car.acceleration = acceleration;
    car.time = time;
    return car;
}

struct car addCar(struct car car1, struct car car2) {
    struct car car;
    car.speed = car1.speed + car2.speed;
    car.angle = car1.angle + car2.angle;
    car.acceleration = car1.acceleration + car2.acceleration;
    car.time = car1.time + car2.time;
    return car;
}

void updateCar(struct car car, double acceleration, double time) {
    car.speed += car.acceleration * time;
    car.angle += car.acceleration * sin(car.angle) * time;
    car.acceleration = acceleration;
}

int main() {
    struct car car1 = createCar(10.0, 0.0, 5.0, 5.0);
    struct car car2 = createCar(5.0, PI/4.0, 3.0, 3.0);
    struct car car3 = createCar(8.0, 3.0, 2.0, 3.0);

    struct car car4 = addCar(car1, car2);
    struct car car5 = addCar(car3, car4);

    updateCar(car5, 4.0, 3.0);

    printf("Speed: %f, Angle: %f, Acceleration: %f, Time: %f\n", car5.speed, car5.angle, car5.acceleration, car5.time);

    return 0;
}