//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <math.h>

void SolarSystem(int planet_num, double x_pos, double y_pos, double z_pos, double mass)
{
    switch (planet_num)
    {
        case 1:
            printf("Planet: Sun\n");
            printf("x-position: %.2lf\n", x_pos);
            printf("y-position: %.2lf\n", y_pos);
            printf("z-position: %.2lf\n", z_pos);
            printf("Mass: %.2lf\n", mass);
            break;
        case 2:
            printf("Planet: Mercury\n");
            printf("x-position: %.2lf\n", x_pos);
            printf("y-position: %.2lf\n", y_pos);
            printf("z-position: %.2lf\n", z_pos);
            printf("Mass: %.2lf\n", mass);
            break;
        case 3:
            printf("Planet: Venus\n");
            printf("x-position: %.2lf\n", x_pos);
            printf("y-position: %.2lf\n", y_pos);
            printf("z-position: %.2lf\n", z_pos);
            printf("Mass: %.2lf\n", mass);
            break;
        case 4:
            printf("Planet: Earth\n");
            printf("x-position: %.2lf\n", x_pos);
            printf("y-position: %.2lf\n", y_pos);
            printf("z-position: %.2lf\n", z_pos);
            printf("Mass: %.2lf\n", mass);
            break;
        case 5:
            printf("Planet: Mars\n");
            printf("x-position: %.2lf\n", x_pos);
            printf("y-position: %.2lf\n", y_pos);
            printf("z-position: %.2lf\n", z_pos);
            printf("Mass: %.2lf\n", mass);
            break;
    }

    if (planet_num < 5)
    {
        SolarSystem(planet_num + 1, x_pos + 1.5 * mass, y_pos, z_pos, mass);
    }
}

int main()
{
    SolarSystem(1, 0.0, 0.0, 0.0, 1.0);
    return 0;
}