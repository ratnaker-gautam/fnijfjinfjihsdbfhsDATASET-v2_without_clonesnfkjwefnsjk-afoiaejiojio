//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void solar_system(int n)
{
    switch (n)
    {
        case 1:
            printf("Mercury:\n");
            printf("Mass: %lf kg\n", 3.30e-3);
            printf("Distance from Sun: %lf km\n", 59.2e6);
            break;
        case 2:
            printf("Venus:\n");
            printf("Mass: %lf kg\n", 4.86e-3);
            printf("Distance from Sun: %lf km\n", 67.2e6);
            break;
        case 3:
            printf("Earth:\n");
            printf("Mass: %lf kg\n", 5.97e24);
            printf("Distance from Sun: %lf km\n", 63.7e6);
            break;
        case 4:
            printf("Mars:\n");
            printf("Mass: %lf kg\n", 0.64e24);
            printf("Distance from Sun: %lf km\n", 248e6);
            break;
        case 5:
            printf("Jupiter:\n");
            printf("Mass: %lf kg\n", 5.90e24);
            printf("Distance from Sun: %lf km\n", 5.20e7);
            break;
        case 6:
            printf("Saturn:\n");
            printf("Mass: %lf kg\n", 5.68e24);
            printf("Distance from Sun: %lf km\n", 8.86e7);
            break;
        case 7:
            printf("Uranus:\n");
            printf("Mass: %lf kg\n", 1.02e24);
            printf("Distance from Sun: %lf km\n", 2.87e8);
            break;
        case 8:
            printf("Neptune:\n");
            printf("Mass: %lf kg\n", 1.01e24);
            printf("Distance from Sun: %lf km\n", 2.79e8);
            break;
    }
    if (n > 8)
    {
        solar_system(n - 1);
    }
}

int main()
{
    solar_system(9);
    return 0;
}