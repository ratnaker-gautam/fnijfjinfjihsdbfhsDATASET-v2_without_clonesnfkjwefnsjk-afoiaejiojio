//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} planet;

typedef struct {
    planet earth;
    planet mars;
} solar_system;

void initialize_planet(planet* planet, double x, double y, double z, double vx, double vy, double vz) {
    planet->x = x;
    planet->y = y;
    planet->z = z;
    planet->vx = vx;
    planet->vy = vy;
    planet->vz = vz;
}

void initialize_solar_system(solar_system* solar_system, double earth_x, double earth_y, double earth_z, double earth_vx, double earth_vy, double earth_vz, double mars_x, double mars_y, double mars_z, double mars_vx, double mars_vy, double mars_vz) {
    initialize_planet(&solar_system->earth, earth_x, earth_y, earth_z, earth_vx, earth_vy, earth_vz);
    initialize_planet(&solar_system->mars, mars_x, mars_y, mars_z, mars_vx, mars_vy, mars_vz);
}

void update_planets(solar_system* solar_system) {
    solar_system->earth.x += solar_system->earth.vx;
    solar_system->earth.y += solar_system->earth.vy;
    solar_system->earth.z += solar_system->earth.vz;
    solar_system->earth.vx += solar_system->earth.vx * 0.01;
    solar_system->earth.vy += solar_system->earth.vy * 0.01;
    solar_system->earth.vz += solar_system->earth.vz * 0.01;

    solar_system->mars.x += solar_system->mars.vx;
    solar_system->mars.y += solar_system->mars.vy;
    solar_system->mars.z += solar_system->mars.vz;
    solar_system->mars.vx += solar_system->mars.vx * 0.01;
    solar_system->mars.vy += solar_system->mars.vy * 0.01;
    solar_system->mars.vz += solar_system->mars.vz * 0.01;
}

int main() {
    srand(time(NULL));

    solar_system solar_system;
    initialize_solar_system(&solar_system, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0);

    while (1) {
        update_planets(&solar_system);
        printf("Earth: (%f, %f, %f) - Mars: (%f, %f, %f)\n", solar_system.earth.x, solar_system.earth.y, solar_system.earth.z, solar_system.mars.x, solar_system.mars.y, solar_system.mars.z);
        sleep(1);
    }

    return 0;
}