//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double mass; // Mass of the planet (in kg)
    double radius; // Radius of the planet (in meters)
    double x; // X position (in meters)
    double y; // Y position (in meters)
} Planet;

typedef struct {
    double mass; // Mass of the object (in kg)
    double x; // X position (in meters)
    double y; // Y position (in meters)
    double velocityX; // X velocity (in m/s)
    double velocityY; // Y velocity (in m/s)
} SpaceObject;

void initPlanet(Planet *planet, double mass, double radius, double x, double y) {
    planet->mass = mass;
    planet->radius = radius;
    planet->x = x;
    planet->y = y;
}

void initSpaceObject(SpaceObject *object, double mass, double x, double y, double velocityX, double velocityY) {
    object->mass = mass;
    object->x = x;
    object->y = y;
    object->velocityX = velocityX;
    object->velocityY = velocityY;
}

double calculateDistance(SpaceObject *object, Planet *planet) {
    return sqrt(pow(object->x - planet->x, 2) + pow(object->y - planet->y, 2));
}

double calculateGravitationalForce(SpaceObject *object, Planet *planet) {
    double distance = calculateDistance(object, planet);
    if (distance <= planet->radius) {
        printf("Object has reached the surface of the planet. No gravitational force can be calculated.\n");
        return 0;
    }
    return (G * object->mass * planet->mass) / (distance * distance);
}

void updateVelocity(SpaceObject *object, Planet *planet, double deltaTime) {
    double force = calculateGravitationalForce(object, planet);
    double acceleration = force / object->mass;

    double angle = atan2(planet->y - object->y, planet->x - object->x);
    object->velocityX += acceleration * cos(angle) * deltaTime;
    object->velocityY += acceleration * sin(angle) * deltaTime;
}

void updatePosition(SpaceObject *object, double deltaTime) {
    object->x += object->velocityX * deltaTime;
    object->y += object->velocityY * deltaTime;
}

void simulate(SpaceObject *object, Planet *planet, double totalTime, double deltaTime) {
    double timeElapsed = 0;
    while (timeElapsed < totalTime) {
        updateVelocity(object, planet, deltaTime);
        updatePosition(object, deltaTime);

        printf("Time: %.2f s | Object Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
                timeElapsed, object->x, object->y, object->velocityX, object->velocityY);

        timeElapsed += deltaTime;
    }
}

int main() {
    Planet earth;
    SpaceObject satellite;

    initPlanet(&earth, 5.972e24, 6371e3, 0, 0); // Earth
    initSpaceObject(&satellite, 1000, 0, 7000e3, 7500, 0); // A satellite above the earth's surface

    printf("Starting simulation...\n");
    printf("Planet mass: %.2e kg | Planet radius: %.2f meters\n", earth.mass, earth.radius);
    printf("Satellite mass: %.2f kg | Initial position: (%.2f, %.2f) meters | Initial velocity: (%.2f, %.2f) m/s\n", 
            satellite.mass, satellite.x, satellite.y, satellite.velocityX, satellite.velocityY);

    double totalTime = 600; // Total simulation time in seconds
    double deltaTime = 1;   // Time step for updates in seconds

    simulate(&satellite, &earth, totalTime, deltaTime);
    
    printf("Simulation complete. Thank you for exploring gravitational forces!\n");
    
    return 0;
}