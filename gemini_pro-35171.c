//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

/* Color definitions for the planets */
#define COLOR_WHITE "\x1B[37m"
#define COLOR_RED "\x1B[31m"
#define COLOR_GREEN "\x1B[32m"
#define COLOR_BLUE "\x1B[34m"
#define COLOR_MAGENTA "\x1B[35m"
#define COLOR_CYAN "\x1B[36m"
#define COLOR_YELLOW "\x1B[33m"
#define COLOR_RESET "\x1B[0m"

/* Planet structure */
typedef struct {
    double mass; // in kilograms
    double radius; // in meters
    double x; // position in meters
    double y; // position in meters
    double vx; // velocity in meters per second
    double vy; // velocity in meters per second
    char *color; // color of the planet
} Planet;

/* Simulation parameters */
const double G = 6.67408e-11; // gravitational constant in N m^2 / kg^2
const double dt = 1000; // time step in seconds
const double max_iterations = 100000; // maximum number of iterations
const int num_planets = 5; // number of planets

/* Create a new planet */
Planet *create_planet(double mass, double radius, double x, double y, double vx, double vy, char *color) {
    Planet *planet = malloc(sizeof(Planet));
    planet->mass = mass;
    planet->radius = radius;
    planet->x = x;
    planet->y = y;
    planet->vx = vx;
    planet->vy = vy;
    planet->color = color;
    return planet;
}

/* Update the velocity of a planet based on the gravitational force of another planet */
void update_velocity(Planet *planet1, Planet *planet2) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * planet1->mass * planet2->mass) / (distance * distance);
    double angle = atan2(dy, dx);
    planet1->vx += force * cos(angle) / planet1->mass * dt;
    planet1->vy += force * sin(angle) / planet1->mass * dt;
}

/* Update the position of a planet based on its velocity */
void update_position(Planet *planet) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
}

/* Check if two planets are colliding */
int are_colliding(Planet *planet1, Planet *planet2) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double distance = sqrt(dx * dx + dy * dy);
    return distance < (planet1->radius + planet2->radius);
}

/* Handle a collision between two planets */
void handle_collision(Planet *planet1, Planet *planet2) {
    // Calculate the new mass, velocity, and position of the combined planet
    planet1->mass += planet2->mass;
    planet1->radius = pow(planet1->mass / planet2->mass, 1.0 / 3.0) * planet1->radius;
    planet1->vx = (planet1->vx * planet1->mass + planet2->vx * planet2->mass) / planet1->mass;
    planet1->vy = (planet1->vy * planet1->mass + planet2->vy * planet2->mass) / planet1->mass;
    planet1->x = (planet1->x * planet1->mass + planet2->x * planet2->mass) / planet1->mass;
    planet1->y = (planet1->y * planet1->mass + planet2->y * planet2->mass) / planet1->mass;
    
    // Free the memory allocated for the collided planet
    free(planet2);
}

/* Main function */
int main() {
    // Create the planets
    Planet *planets[num_planets];
    planets[0] = create_planet(5.972e24, 6371e3, 0, 0, 0, 0, COLOR_BLUE);
    planets[1] = create_planet(1.899e27, 69911e3, 1.5e11, 0, 0, 23400, COLOR_WHITE);
    planets[2] = create_planet(9.383e25, 56234e3, 2.5e11, 0, 0, 24000, COLOR_RED);
    planets[3] = create_planet(6.419e23, 3397e3, 4.0e11, 0, 0, 23000, COLOR_GREEN);
    planets[4] = create_planet(1.86e22, 71492e3, 6.0e11, 0, 0, 22000, COLOR_YELLOW);
 
    // Run the simulation
    int iteration = 0;
    while (iteration < max_iterations) {
        // Update the velocities of the planets
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                update_velocity(planets[i], planets[j]);
            }
        }
        
        // Update the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            update_position(planets[i]);
        }
        
        // Check for collisions
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                if (are_colliding(planets[i], planets[j])) {
                    handle_collision(planets[i], planets[j]);
                }
            }
        }
        
        // Clear the screen
        printf("\033[2J");
        printf("\033[0;0H");
        
        // Draw the planets
        for (int i = 0; i < num_planets; i++) {
            printf(planets[i]->color);
            printf("o");
            printf(COLOR_RESET);
        }
        
        // Increment the iteration count
        iteration++;
        
        // Sleep for a short period of time
        usleep(100000);
    }
    
    // Free the memory allocated for the planets
    for (int i = 0; i < num_planets; i++) {
        free(planets[i]);
    }
    
    return 0;
}