//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[50];
    double mass; // Mass in kg
    double x;    // x position in meters
    double y;    // y position in meters
} Planet;

void calculate_gravity(Planet *p1, Planet *p2) {
    double distance = sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
    if (distance == 0) {
        printf("The planets %s and %s are in the same position!\n", p1->name, p2->name);
        return;
    }

    double force = G * (p1->mass * p2->mass) / (distance * distance);
    printf("The gravitational force between %s and %s is: %.2e N\n", p1->name, p2->name, force);
}

void input_planet_data(Planet *planet) {
    printf("Enter the name of the planet: ");
    scanf(" %[^\n]", planet->name);
    printf("Enter the mass of %s (in kg): ", planet->name);
    scanf("%lf", &planet->mass);
    printf("Enter the x position of %s (in meters): ", planet->name);
    scanf("%lf", &planet->x);
    printf("Enter the y position of %s (in meters): ", planet->name);
    scanf("%lf", &planet->y);
}

int main() {
    int num_planets, i, j;

    printf("Welcome to the Cosmic Gravity Simulator!\n");
    printf("How many planets do you want to simulate? ");
    scanf("%d", &num_planets);

    if (num_planets < 2) {
        printf("You need at least two planets to calculate gravitational force!\n");
        return 1;
    }

    Planet *planets = malloc(num_planets * sizeof(Planet));
    if (planets == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (i = 0; i < num_planets; i++) {
        printf("\n--- Enter details for Planet %d ---\n", i + 1);
        input_planet_data(&planets[i]);
    }

    printf("\nCalculating gravitational forces between the planets...\n");
    for (i = 0; i < num_planets; i++) {
        for (j = i + 1; j < num_planets; j++) {
            calculate_gravity(&planets[i], &planets[j]);
        }
    }

    free(planets);
    printf("\nThanks for using the Cosmic Gravity Simulator! Until next time, keep exploring the cosmos!\n");

    return 0;
}