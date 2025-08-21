//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
#include <stdio.h>
#include <math.h>

int main()
{
    int year;
    float planetMass[8];
    float planetRadius[8];
    float planetOrbit[8];
    float planetSpeed[8];
    float planetMassSun[8];

    printf("Surprised to see a solar system!\n");

    printf("Enter the mass of each planet in Earth masses (1 Earth mass = 5.972e24 kg):\n");
    scanf("%d %d %d %d %d %d %d %d", &planetMass[0], &planetMass[1], &planetMass[2], &planetMass[3], &planetMass[4], &planetMass[5], &planetMass[6], &planetMass[7]);

    printf("Enter the radius of each planet in kilometers:\n");
    scanf("%f %f %f %f %f %f %f %f", &planetRadius[0], &planetRadius[1], &planetRadius[2], &planetRadius[3], &planetRadius[4], &planetRadius[5], &planetRadius[6], &planetRadius[7]);

    printf("Enter the orbit of each planet in AU:\n");
    scanf("%f %f %f %f %f %f %f %f", &planetOrbit[0], &planetOrbit[1], &planetOrbit[2], &planetOrbit[3], &planetOrbit[4], &planetOrbit[5], &planetOrbit[6], &planetOrbit[7]);

    printf("Enter the speed of each planet in m/s:\n");
    scanf("%f %f %f %f %f %f %f %f", &planetSpeed[0], &planetSpeed[1], &planetSpeed[2], &planetSpeed[3], &planetSpeed[4], &planetSpeed[5], &planetSpeed[6], &planetSpeed[7]);

    printf("Enter the mass of the Sun in Earth masses (1 Earth mass = 5.972e24 kg):\n");
    scanf("%f", &planetMassSun[0]);

    printf("Enter the radius of the Sun in kilometers:\n");
    scanf("%f", &planetRadius[8]);

    printf("Enter the orbit of the Sun in AU:\n");
    scanf("%f", &planetOrbit[8]);

    printf("Enter the speed of the Sun in m/s:\n");
    scanf("%f", &planetSpeed[8]);

    printf("Enter the number of years to simulate (in Earth years):\n");
    scanf("%d", &year);

    for (int i = 0; i < 8; i++) {
        planetSpeed[i] = planetOrbit[i] * planetMass[i] / (planetMassSun[i] * pow(planetOrbit[i], 2));
    }

    for (int i = 0; i < 8; i++) {
        printf("Planet %d: Mass = %f kg, Radius = %f km, Orbit = %f AU, Speed = %f m/s\n", i + 1, planetMass[i], planetRadius[i], planetOrbit[i], planetSpeed[i]);
    }

    printf("Sun: Mass = %f kg, Radius = %f km, Orbit = %f AU, Speed = %f m/s\n", planetMassSun[0], planetRadius[8], planetOrbit[8], planetSpeed[8]);

    for (int year = 0; year < year; year++) {
        for (int i = 0; i < 8; i++) {
            planetOrbit[i] += planetSpeed[i] / year;
        }

        printf("Year %d: Orbit = ", year + 1);
        for (int i = 0; i < 8; i++) {
            printf("%f ", planetOrbit[i]);
        }
        printf("\n");
    }

    return 0;
}