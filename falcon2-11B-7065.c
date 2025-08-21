//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define GRAVITY_CONSTANT 6.674e-11
#define PLANET_MASS 5.972e24
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24
#define MOON_MASS 7.342e22
#define RADIUS_PLANET 6371.0
#define RADIUS_SUN 696000.0
#define RADIUS_MOON 1737.1
#define DISTANCE_PLANET_SUN 149.6e6
#define DISTANCE_MOON_PLANET 384400.0
#define TIME_STEP 60
int main() {
    srand(time(NULL));
    double planet_x = 0.0, planet_y = 0.0, planet_z = 0.0, sun_x = 0.0, sun_y = 0.0, sun_z = 0.0, moon_x = 0.0, moon_y = 0.0, moon_z = 0.0;
    int num_steps = 1000000;
    double distance_planet_sun = DISTANCE_PLANET_SUN / RADIUS_PLANET;
    double distance_moon_planet = DISTANCE_MOON_PLANET / RADIUS_PLANET;
    for (int i = 0; i < num_steps; i++) {
        planet_x += (rand() / (double)RAND_MAX) * 2 - 1;
        planet_y += (rand() / (double)RAND_MAX) * 2 - 1;
        planet_z += (rand() / (double)RAND_MAX) * 2 - 1;
        sun_x += (rand() / (double)RAND_MAX) * 2 - 1;
        sun_y += (rand() / (double)RAND_MAX) * 2 - 1;
        sun_z += (rand() / (double)RAND_MAX) * 2 - 1;
        moon_x += (rand() / (double)RAND_MAX) * 2 - 1;
        moon_y += (rand() / (double)RAND_MAX) * 2 - 1;
        moon_z += (rand() / (double)RAND_MAX) * 2 - 1;
        double force_planet_sun = -GRAVITY_CONSTANT * SUN_MASS / pow(distance_planet_sun, 2);
        double force_moon_planet = -GRAVITY_CONSTANT * MOON_MASS / pow(distance_moon_planet, 2);
        double force_sun_planet = GRAVITY_CONSTANT * PLANET_MASS / pow(distance_planet_sun, 2);
        double force_sun_moon = GRAVITY_CONSTANT * SUN_MASS / pow(distance_planet_sun, 2);
        double force_moon_planet_x = force_moon_planet * (moon_x - planet_x) / distance_moon_planet;
        double force_moon_planet_y = force_moon_planet * (moon_y - planet_y) / distance_moon_planet;
        double force_moon_planet_z = force_moon_planet * (moon_z - planet_z) / distance_moon_planet;
        double force_sun_moon_x = force_sun_moon * (sun_x - moon_x) / distance_planet_sun;
        double force_sun_moon_y = force_sun_moon * (sun_y - moon_y) / distance_planet_sun;
        double force_sun_moon_z = force_sun_moon * (sun_z - moon_z) / distance_planet_sun;
        planet_x += TIME_STEP * (force_planet_sun + force_sun_planet + force_sun_moon + force_moon_planet_x);
        planet_y += TIME_STEP * (force_planet_sun + force_sun_planet + force_sun_moon + force_moon_planet_y);
        planet_z += TIME_STEP * (force_planet_sun + force_sun_planet + force_sun_moon + force_moon_planet_z);
        sun_x += TIME_STEP * (force_sun_moon + force_sun_planet);
        sun_y += TIME_STEP * (force_sun_moon + force_sun_planet);
        sun_z += TIME_STEP * (force_sun_moon + force_sun_planet);
        moon_x += TIME_STEP * (force_moon_planet_x);
        moon_y += TIME_STEP * (force_moon_planet_y);
        moon_z += TIME_STEP * (force_moon_planet_z);
    }
    printf("Planet x: %.3f\n", planet_x);
    printf("Planet y: %.3f\n", planet_y);
    printf("Planet z: %.3f\n", planet_z);
    printf("Sun x: %.3f\n", sun_x);
    printf("Sun y: %.3f\n", sun_y);
    printf("Sun z: %.3f\n", sun_z);
    printf("Moon x: %.3f\n", moon_x);
    printf("Moon y: %.3f\n", moon_y);
    printf("Moon z: %.3f\n", moon_z);
    return 0;
}