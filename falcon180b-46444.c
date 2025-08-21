//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

// Function to calculate the force between two objects
double calc_force(double m1, double m2, double r) {
    return G * m1 * m2 / pow(r, 2);
}

int main() {
    // Initialize variables
    double m1, m2, r, force;
    int choice;

    // Get user input for mass and distance
    printf("Enter mass of first object: ");
    scanf("%lf", &m1);
    printf("Enter mass of second object: ");
    scanf("%lf", &m2);
    printf("Enter distance between objects: ");
    scanf("%lf", &r);

    // Calculate force between objects
    force = calc_force(m1, m2, r);

    // Print results
    printf("The force between the two objects is: %lf\n", force);

    // Ask user if they want to calculate again
    printf("Do you want to calculate again? (y/n): ");
    scanf(" %c", &choice);

    // Repeat if user chooses to
    while (choice == 'y' || choice == 'Y') {
        // Get new user input
        printf("Enter mass of first object: ");
        scanf("%lf", &m1);
        printf("Enter mass of second object: ");
        scanf("%lf", &m2);
        printf("Enter distance between objects: ");
        scanf("%lf", &r);

        // Calculate force between objects
        force = calc_force(m1, m2, r);

        // Print results
        printf("The force between the two objects is: %lf\n", force);

        // Ask user if they want to calculate again
        printf("Do you want to calculate again? (y/n): ");
        scanf(" %c", &choice);
    }

    return 0;
}