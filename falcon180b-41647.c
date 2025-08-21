//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct vector {
    double x, y, z;
};

struct force {
    struct vector direction;
    double magnitude;
};

void add_forces(struct force *result, struct force *a, struct force *b) {
    result->direction.x = a->direction.x + b->direction.x;
    result->direction.y = a->direction.y + b->direction.y;
    result->direction.z = a->direction.z + b->direction.z;
    result->magnitude = a->magnitude + b->magnitude;
}

void print_vector(struct vector v) {
    printf("(%g, %g, %g)\n", v.x, v.y, v.z);
}

void print_force(struct force f) {
    printf("(%g, %g, %g) %g\n", f.direction.x, f.direction.y, f.direction.z, f.magnitude);
}

int main() {
    struct vector position = {0, 0, 0};
    struct vector velocity = {0, 0, 0};
    struct force gravity = {{0, 0, -9.8}, 9.8};

    int i;
    for (i = 0; i < 10; i++) {
        double time = i / 10.0;
        double acceleration = gravity.magnitude / 9.8;
        double new_velocity = velocity.y + acceleration * time;
        velocity.y = new_velocity;
        position.y = position.y + 0.5 * acceleration * pow(time, 2.0);
        printf("Position at time %g: ", time);
        print_vector(position);
        printf("Velocity at time %g: ", time);
        print_vector(velocity);
    }

    return 0;
}