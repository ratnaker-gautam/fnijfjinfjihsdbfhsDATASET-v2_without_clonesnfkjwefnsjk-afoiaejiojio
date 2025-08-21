//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double vx, vy, vz;
} Velocity;

Vector position;
Velocity velocity;
double time_travel_speed;

void move(double dt) {
    velocity.vx += cos(position.y * PI / 180) * sin(position.z * PI / 180) * dt;
    velocity.vy += sin(position.x * PI / 180) * cos(position.z * PI / 180) * dt;
    velocity.vz += sin(position.x * PI / 180) * sin(position.y * PI / 180) * dt;

    position.x += velocity.vx * dt;
    position.y += velocity.vy * dt;
    position.z += velocity.vz * dt;
}

void time_travel(double dt) {
    move(dt);
    position.x += time_travel_speed * dt;
    position.y += time_travel_speed * dt;
    position.z += time_travel_speed * dt;
}

void display() {
    printf("Current position: (%lf, %lf, %lf)\n", position.x, position.y, position.z);
}

int main() {
    srand(time(NULL));

    position.x = rand() % 1000;
    position.y = rand() % 1000;
    position.z = rand() % 1000;

    time_travel_speed = 10.0;

    while (1) {
        move(0.1);
        display();
        sleep(1);
        time_travel(1.0);
    }

    return 0;
}