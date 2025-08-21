//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: visionary
#include <stdio.h>
#include <math.h>
#include <time.h>

void simulate_solar_system();

int main()
{
    printf("Welcome to the Solar System Simulation!\n");
    printf("Press any key to start the simulation...\n");
    getchar();
    simulate_solar_system();
    printf("Simulation complete.\n");
    return 0;
}

void simulate_solar_system()
{
    const double PI = 3.14159265358979323846;

    double sun_x, sun_y, sun_z;
    double earth_x, earth_y, earth_z;
    double moon_x, moon_y, moon_z;

    srand(time(NULL));

    sun_x = 0.0;
    sun_y = 0.0;
    sun_z = 0.0;

    earth_x = 1.0;
    earth_y = 0.0;
    earth_z = 0.0;

    moon_x = 1.0;
    moon_y = 0.0;
    moon_z = 0.0;

    double dt = 0.01;
    double t = 0.0;

    while (t <= 1.0)
    {
        t += dt;

        sun_x += dt * 0.99;
        sun_y += dt * 0.00;
        sun_z += dt * 0.00;

        earth_x += dt * 1.0;
        earth_y += dt * 0.00;
        earth_z += dt * 0.00;

        moon_x += dt * 1.0;
        moon_y += dt * 0.00;
        moon_z += dt * 0.00;

        printf("Time: %.3f\n", t);
        printf("Sun: (%f, %f, %f)\n", sun_x, sun_y, sun_z);
        printf("Earth: (%f, %f, %f)\n", earth_x, earth_y, earth_z);
        printf("Moon: (%f, %f, %f)\n", moon_x, moon_y, moon_z);
    }
}