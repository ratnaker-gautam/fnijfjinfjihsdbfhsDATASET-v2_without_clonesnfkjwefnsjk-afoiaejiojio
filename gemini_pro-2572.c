//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in N m^2 / kg^2
#define AU 1.495978707e11 // Astronomical unit in meters
#define DAY 86400 // Seconds in a day

// Initialize the planets
typedef struct planet {
    double mass; // Mass in kg
    double x; // X-coordinate in meters
    double y; // Y-coordinate in meters
    double vx; // X-velocity in meters per second
    double vy; // Y-velocity in meters per second
} planet;

planet sun = {
    1.989e30, // Mass of the Sun in kg
    0, // X-coordinate of the Sun in meters
    0, // Y-coordinate of the Sun in meters
    0, // X-velocity of the Sun in meters per second
    0, // Y-velocity of the Sun in meters per second
};

planet earth = {
    5.972e24, // Mass of the Earth in kg
    -1.518e11, // X-coordinate of the Earth in meters
    0, // Y-coordinate of the Earth in meters
    0, // X-velocity of the Earth in meters per second
    30000 // Y-velocity of the Earth in meters per second
};

planet mars = {
    6.417e23, // Mass of Mars in kg
    -2.492e11, // X-coordinate of Mars in meters
    0, // Y-coordinate of Mars in meters
    0, // X-velocity of Mars in meters per second
    24000 // Y-velocity of Mars in meters per second
};

planet jupiter = {
    1.898e27, // Mass of Jupiter in kg
    -7.785e11, // X-coordinate of Jupiter in meters
    0, // Y-coordinate of Jupiter in meters
    0, // X-velocity of Jupiter in meters per second
    13000 // Y-velocity of Jupiter in meters per second
};

planet saturn = {
    5.684e26, // Mass of Saturn in kg
    -1.433e12, // X-coordinate of Saturn in meters
    0, // Y-coordinate of Saturn in meters
    0, // X-velocity of Saturn in meters per second
    9000 // Y-velocity of Saturn in meters per second
};

planet uranus = {
    8.683e25, // Mass of Uranus in kg
    -2.872e12, // X-coordinate of Uranus in meters
    0, // Y-coordinate of Uranus in meters
    0, // X-velocity of Uranus in meters per second
    6800 // Y-velocity of Uranus in meters per second
};

planet neptune = {
    1.024e26, // Mass of Neptune in kg
    -4.504e12, // X-coordinate of Neptune in meters
    0, // Y-coordinate of Neptune in meters
    0, // X-velocity of Neptune in meters per second
    5400 // Y-velocity of Neptune in meters per second
};

// Calculate the force between two planets
void calculate_force(planet *p1, planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx*dx + dy*dy);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->vx += f * dx / r * DAY;
    p1->vy += f * dy / r * DAY;
    p2->vx -= f * dx / r * DAY;
    p2->vy -= f * dy / r * DAY;
}

// Update the positions and velocities of the planets
void update_positions() {
    // Calculate the force between the Sun and each planet
    calculate_force(&sun, &earth);
    calculate_force(&sun, &mars);
    calculate_force(&sun, &jupiter);
    calculate_force(&sun, &saturn);
    calculate_force(&sun, &uranus);
    calculate_force(&sun, &neptune);

    // Calculate the force between each pair of planets
    calculate_force(&earth, &mars);
    calculate_force(&earth, &jupiter);
    calculate_force(&earth, &saturn);
    calculate_force(&earth, &uranus);
    calculate_force(&earth, &neptune);

    calculate_force(&mars, &jupiter);
    calculate_force(&mars, &saturn);
    calculate_force(&mars, &uranus);
    calculate_force(&mars, &neptune);

    calculate_force(&jupiter, &saturn);
    calculate_force(&jupiter, &uranus);
    calculate_force(&jupiter, &neptune);

    calculate_force(&saturn, &uranus);
    calculate_force(&saturn, &neptune);

    calculate_force(&uranus, &neptune);

    // Update the positions and velocities of the planets
    sun.x += sun.vx * DAY;
    sun.y += sun.vy * DAY;
    earth.x += earth.vx * DAY;
    earth.y += earth.vy * DAY;
    mars.x += mars.vx * DAY;
    mars.y += mars.vy * DAY;
    jupiter.x += jupiter.vx * DAY;
    jupiter.y += jupiter.vy * DAY;
    saturn.x += saturn.vx * DAY;
    saturn.y += saturn.vy * DAY;
    uranus.x += uranus.vx * DAY;
    uranus.y += uranus.vy * DAY;
    neptune.x += neptune.vx * DAY;
    neptune.y += neptune.vy * DAY;
}

// Print the positions of the planets
void print_positions() {
    printf("Sun: (%.2lf, %.2lf)\n", sun.x / AU, sun.y / AU);
    printf("Earth: (%.2lf, %.2lf)\n", earth.x / AU, earth.y / AU);
    printf("Mars: (%.2lf, %.2lf)\n", mars.x / AU, mars.y / AU);
    printf("Jupiter: (%.2lf, %.2lf)\n", jupiter.x / AU, jupiter.y / AU);
    printf("Saturn: (%.2lf, %.2lf)\n", saturn.x / AU, saturn.y / AU);
    printf("Uranus: (%.2lf, %.2lf)\n", uranus.x / AU, uranus.y / AU);
    printf("Neptune: (%.2lf, %.2lf)\n", neptune.x / AU, neptune.y / AU);
}

// Main function
int main() {
    // Simulate the solar system for 100 days
    for (int i = 0; i < 100; i++) {
        update_positions();
    }

    // Print the final positions of the planets
    print_positions();

    return 0;
}