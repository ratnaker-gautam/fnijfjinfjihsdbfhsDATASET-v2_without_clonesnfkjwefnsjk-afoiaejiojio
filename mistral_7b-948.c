//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double mass;
    double radius;
} planet;

void solar_system_init(planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        strcpy(planets[i].name, "");
        planets[i].mass = 0.0;
        planets[i].radius = 0.0;
    }
}

int main() {
    int num_planets;
    planet solar_system[10];
    double distance, mass, radius;

    printf("Welcome to The Cosmic Calculator! \n");
    printf("How many planets does your solar system have?\n");
    scanf("%d", &num_planets);

    solar_system_init(solar_system, num_planets);

    for (int i = 0; i < num_planets; i++) {
        printf("Enter the name of planet %d: ", i + 1);
        scanf("%s", solar_system[i].name);

        printf("Enter the mass of %s in kilograms: ", solar_system[i].name);
        scanf("%lf", &solar_system[i].mass);

        printf("Enter the radius of %s in kilometers: ", solar_system[i].name);
        scanf("%lf", &solar_system[i].radius);
    }

    printf("\nSolar System Information:\n");

    for (int i = 0; i < num_planets; i++) {
        printf("\nPlanet %s:\n", solar_system[i].name);
        printf("Mass: %.2f kilograms\n", solar_system[i].mass);
        printf("Radius: %.2f kilometers\n", solar_system[i].radius);

        // Calculate and print planet's surface area
        double surface_area = 4 * PI * pow(solar_system[i].radius, 2);
        printf("Surface Area: %.2f square kilometers\n", surface_area);

        // Calculate and print planet's volume
        double volume = (4.0 / 3.0) * PI * pow(solar_system[i].radius, 3);
        printf("Volume: %.2f cubic kilometers\n", volume);
    }

    printf("\nEnter the distance between the first and second planet in your solar system (in kilometers): ");
    scanf("%lf", &distance);

    // Calculate and print the mass of the combined solar system
    double total_mass = 0.0;
    for (int i = 0; i < num_planets; i++) {
        total_mass += solar_system[i].mass;
    }

    double combined_mass = total_mass + ((332946.0 * 1.3271244e24) / pow(distance, 2.0));
    printf("\nThe combined mass of your solar system is %.2e kilograms.\n", combined_mass);

    return 0;
}