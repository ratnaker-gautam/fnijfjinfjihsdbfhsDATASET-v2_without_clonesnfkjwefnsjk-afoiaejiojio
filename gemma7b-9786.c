//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Define parameters
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double dt = 0.02;
    double t = 0.0;
    double wind_speed = 2.0;
    double wind_direction = 30.0;
    double temperature = 20.0;
    double humidity = 50.0;

    // Initialize simulation
    printf("Beginning weather simulation...\n");

    // Loop for simulation time
    while (t < 10.0)
    {
        // Calculate wind velocity components
        double u = wind_speed * sin(wind_direction * M_PI / 180.0);
        double v = wind_speed * cos(wind_direction * M_PI / 180.0);

        // Update position
        x += u * dt;
        y += v * dt;
        z += 0.5 * 9.81 * dt * dt;

        // Calculate temperature change
        double delta_t = 0.0;
        if (z > 0.0)
        {
            delta_t = -0.02 * temperature * (z - 0.0) / 100.0;
        }

        // Update temperature
        temperature += delta_t;

        // Update humidity
        humidity = 50.0 * exp(-0.622 * temperature / 230.0);

        // Display weather conditions
        printf("Time: %.2lf, Position: (%.2lf, %.2lf, %.2lf), Temperature: %.2lf, Humidity: %.2lf%\n", t, x, y, z, temperature, humidity);

        // Increment time
        t += dt;
    }

    // End simulation
    printf("End of weather simulation.\n");

    return 0;
}