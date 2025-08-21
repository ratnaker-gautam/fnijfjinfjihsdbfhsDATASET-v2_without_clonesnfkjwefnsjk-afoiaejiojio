//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y, z;
    double mass;
    double velocity_x, velocity_y, velocity_z;
} Planet;

int main() {
    Planet earth, mars, jupiter;
    
    earth.x = 0;
    earth.y = 0;
    earth.z = 0;
    earth.mass = 5.972e24;
    earth.velocity_x = 0;
    earth.velocity_y = 0;
    earth.velocity_z = 0;
    
    mars.x = 1.5;
    mars.y = 0;
    mars.z = 0;
    mars.mass = 6.39e23;
    mars.velocity_x = 0;
    mars.velocity_y = 0;
    mars.velocity_z = 0;
    
    jupiter.x = 5.2;
    jupiter.y = 0;
    jupiter.z = 0;
    jupiter.mass = 1.898e27;
    jupiter.velocity_x = 0;
    jupiter.velocity_y = 0;
    jupiter.velocity_z = 0;
    
    int num_planets = 3;
    Planet* planets[num_planets];
    
    planets[0] = &earth;
    planets[1] = &mars;
    planets[2] = &jupiter;
    
    double G = 6.674e-11;
    double dt = 0.1;
    
    for (int i = 0; i < num_planets; i++) {
        double Fx, Fy, Fz;
        double vx, vy, vz;
        double F, v;
        double m1, m2;
        
        for (int j = 0; j < num_planets; j++) {
            if (i!= j) {
                m1 = planets[i]->mass;
                m2 = planets[j]->mass;
                
                Fx = G * m1 * planets[j]->x / (sqrt(pow(planets[j]->x - planets[i]->x, 2) + pow(planets[j]->y - planets[i]->y, 2) + pow(planets[j]->z - planets[i]->z, 2)));
                Fy = G * m1 * planets[j]->y / (sqrt(pow(planets[j]->x - planets[i]->x, 2) + pow(planets[j]->y - planets[i]->y, 2) + pow(planets[j]->z - planets[i]->z, 2)));
                Fz = G * m1 * planets[j]->z / (sqrt(pow(planets[j]->x - planets[i]->x, 2) + pow(planets[j]->y - planets[i]->y, 2) + pow(planets[j]->z - planets[i]->z, 2)));
                
                vx = planets[i]->velocity_x;
                vy = planets[i]->velocity_y;
                vz = planets[i]->velocity_z;
                
                v = sqrt(pow(vx, 2) + pow(vy, 2) + pow(vz, 2));
                
                planets[i]->velocity_x += (Fx / m1) / v * dt;
                planets[i]->velocity_y += (Fy / m1) / v * dt;
                planets[i]->velocity_z += (Fz / m1) / v * dt;
                
                Fx = G * m2 * planets[i]->x / (sqrt(pow(planets[i]->x - planets[j]->x, 2) + pow(planets[i]->y - planets[j]->y, 2) + pow(planets[i]->z - planets[j]->z, 2)));
                Fy = G * m2 * planets[i]->y / (sqrt(pow(planets[i]->x - planets[j]->x, 2) + pow(planets[i]->y - planets[j]->y, 2) + pow(planets[i]->z - planets[j]->z, 2)));
                Fz = G * m2 * planets[i]->z / (sqrt(pow(planets[i]->x - planets[j]->x, 2) + pow(planets[i]->y - planets[j]->y, 2) + pow(planets[i]->z - planets[j]->z, 2)));
                
                vx = planets[j]->velocity_x;
                vy = planets[j]->velocity_y;
                vz = planets[j]->velocity_z;
                
                v = sqrt(pow(vx, 2) + pow(vy, 2) + pow(vz, 2));
                
                planets[j]->velocity_x += (Fx / m2) / v * dt;
                planets[j]->velocity_y += (Fy / m2) / v * dt;
                planets[j]->velocity_z += (Fz / m2) / v * dt;
            }
        }
    }
    
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (x=%f, y=%f, z=%f), (velocity_x=%f, velocity_y=%f, velocity_z=%f)\n", i+1, planets[i]->x, planets[i]->y, planets[i]->z, planets[i]->velocity_x, planets[i]->velocity_y, planets[i]->velocity_z);
    }
    
    return 0;
}