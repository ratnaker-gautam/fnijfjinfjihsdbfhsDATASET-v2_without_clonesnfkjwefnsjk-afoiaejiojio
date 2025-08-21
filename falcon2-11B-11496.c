//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: active
#include <stdio.h>
#include <math.h>

struct planet {
    double mass;
    double radius;
    double distance;
    double velocity;
};

struct planet earth = {1.989e30, 6371e3, 149.6e9, 30.2};
struct planet mars = {6.418e23, 3391e3, 227.9e9, 24.1};
struct planet jupiter = {1.898e27, 69911e3, 778.6e9, 13.1};
struct planet saturn = {5.684e26, 58274e3, 1427.3e9, 9.69};

double calculate_distance(double mass, double radius) {
    return pow(radius, 3) / pow(mass, 1/3);
}

double calculate_velocity(double distance) {
    return (2 * M_PI * distance) / (86400);
}

void update_planets() {
    earth.distance += calculate_velocity(calculate_distance(earth.mass, earth.radius));
    earth.velocity = calculate_velocity(earth.distance);

    mars.distance += calculate_velocity(calculate_distance(mars.mass, mars.radius));
    mars.velocity = calculate_velocity(mars.distance);

    jupiter.distance += calculate_velocity(calculate_distance(jupiter.mass, jupiter.radius));
    jupiter.velocity = calculate_velocity(jupiter.distance);

    saturn.distance += calculate_velocity(calculate_distance(saturn.mass, saturn.radius));
    saturn.velocity = calculate_velocity(saturn.distance);
}

int main() {
    printf("Earth's Mass: %f\n", earth.mass);
    printf("Earth's Radius: %f\n", earth.radius);
    printf("Earth's Distance: %f\n", earth.distance);
    printf("Earth's Velocity: %f\n\n", earth.velocity);

    printf("Mars's Mass: %f\n", mars.mass);
    printf("Mars's Radius: %f\n", mars.radius);
    printf("Mars's Distance: %f\n", mars.distance);
    printf("Mars's Velocity: %f\n\n", mars.velocity);

    printf("Jupiter's Mass: %f\n", jupiter.mass);
    printf("Jupiter's Radius: %f\n", jupiter.radius);
    printf("Jupiter's Distance: %f\n", jupiter.distance);
    printf("Jupiter's Velocity: %f\n\n", jupiter.velocity);

    printf("Saturn's Mass: %f\n", saturn.mass);
    printf("Saturn's Radius: %f\n", saturn.radius);
    printf("Saturn's Distance: %f\n", saturn.distance);
    printf("Saturn's Velocity: %f\n\n", saturn.velocity);

    update_planets();
    printf("Earth's Mass: %f\n", earth.mass);
    printf("Earth's Radius: %f\n", earth.radius);
    printf("Earth's Distance: %f\n", earth.distance);
    printf("Earth's Velocity: %f\n\n", earth.velocity);

    printf("Mars's Mass: %f\n", mars.mass);
    printf("Mars's Radius: %f\n", mars.radius);
    printf("Mars's Distance: %f\n", mars.distance);
    printf("Mars's Velocity: %f\n\n", mars.velocity);

    printf("Jupiter's Mass: %f\n", jupiter.mass);
    printf("Jupiter's Radius: %f\n", jupiter.radius);
    printf("Jupiter's Distance: %f\n", jupiter.distance);
    printf("Jupiter's Velocity: %f\n\n", jupiter.velocity);

    printf("Saturn's Mass: %f\n", saturn.mass);
    printf("Saturn's Radius: %f\n", saturn.radius);
    printf("Saturn's Distance: %f\n", saturn.distance);
    printf("Saturn's Velocity: %f\n\n", saturn.velocity);

    return 0;
}