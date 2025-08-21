//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
#include <stdio.h>

double planet_distance(double x, double y, double z)
{
    double distance = sqrt(x * x + y * y + z * z);
    return distance;
}

void simulate_solar_system()
{
    double sun_x = 0.0;
    double sun_y = 0.0;
    double sun_z = 0.0;
    double earth_x = 0.0;
    double earth_y = 0.0;
    double earth_z = 0.0;
    double mars_x = 0.0;
    double mars_y = 0.0;
    double mars_z = 0.0;

    double distance_to_sun = 0.0;
    double distance_to_earth = 0.0;
    double distance_to_mars = 0.0;

    for (int i = 0; i < 100; i++) {
        sun_x += 1.0;
        sun_y += 0.0;
        sun_z += 0.0;
        earth_x += 2.0 * sin(sun_x) * cos(sun_y);
        earth_y += 2.0 * sin(sun_y);
        earth_z += 0.0;
        mars_x += 4.0 * sin(sun_x) * cos(sun_y) * cos(sun_z);
        mars_y += 4.0 * sin(sun_y) * cos(sun_z);
        mars_z += 4.0 * sin(sun_z);

        distance_to_sun = planet_distance(sun_x, sun_y, sun_z);
        distance_to_earth = planet_distance(earth_x, earth_y, earth_z);
        distance_to_mars = planet_distance(mars_x, mars_y, mars_z);

        printf("Day %d\n", i + 1);
        printf("Distance to Sun: %f\n", distance_to_sun);
        printf("Distance to Earth: %f\n", distance_to_earth);
        printf("Distance to Mars: %f\n", distance_to_mars);
    }
}

int main()
{
    simulate_solar_system();

    return 0;
}