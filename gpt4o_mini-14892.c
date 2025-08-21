//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: medieval
#include <stdio.h>
#include <math.h>

#define G 0.0000000000667430  // Gravitational constant for simulation

typedef struct {
    char name[50];
    double mass;  // Mass in kilograms
    double x;     // X-coordinate in meters
    double y;     // Y-coordinate in meters
} CelestialBody;

// Function to calculate the gravitational force between two bodies
double calculate_gravity(CelestialBody a, CelestialBody b) {
    double distance_x = b.x - a.x;
    double distance_y = b.y - a.y;
    double distance_squared = distance_x * distance_x + distance_y * distance_y;
    
    if (distance_squared == 0) {
        return 0;  // Avoid collision case
    }
    
    return (G * a.mass * b.mass) / distance_squared;
}

// Function to display the information of a celestial body
void display_body(CelestialBody body) {
    printf("Body: %s\n", body.name);
    printf("Mass: %.2e kg\n", body.mass);
    printf("Position: (%.2f, %.2f)\n", body.x, body.y);
    printf("-----------------------------------\n");
}

// Main function to run the simulation
int main() {
    CelestialBody sun = {"Solarius", 1.989e30, 0.0, 0.0}; // Mass of Sun
    CelestialBody moon = {"Lunaris", 7.34767309e22, 384400000.0, 0.0}; // Mass of Moon

    // Display celestial bodies
    display_body(sun);
    display_body(moon);
    
    // Calculate gravitational force
    double gravitational_force = calculate_gravity(sun, moon);
    
    // Output the result
    printf("The gravitational force between %s and %s is: %.2e N\n", sun.name, moon.name, gravitational_force);
    
    // Adding more celestial bodies to the simulation
    CelestialBody star = {"Stellarion", 1.0e29, 1.0e11, 1.0e11}; // Example of another distant star
    display_body(star);
    
    double force_with_star = calculate_gravity(sun, star);
    printf("The gravitational force between %s and %s is: %.2e N\n", sun.name, star.name, force_with_star);
    
    // Simulate the battle of gravity: Determine which body has a greater force on the moon
    double force_on_moon_by_sun = calculate_gravity(sun, moon);
    double force_on_moon_by_star = calculate_gravity(star, moon);
    
    if (force_on_moon_by_sun > force_on_moon_by_star) {
        printf("The might of %s prevails upon the moon!\n", sun.name);
    } else {
        printf("The distant %s threatens the moon's peace!\n", star.name);
    }
    
    // Concluding remarks
    printf("-----------------------------------\n");
    printf("This simulation of celestial bodies demonstrates the great principles of gravity as decreed by the ancient scrolls.\n");
    printf("May the stars guide you on your quest through the cosmos!\n");
    
    return 0;
}