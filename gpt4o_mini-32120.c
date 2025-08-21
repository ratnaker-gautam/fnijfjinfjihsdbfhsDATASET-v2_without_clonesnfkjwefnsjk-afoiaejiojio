//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11  // Universal gravitational constant (m^3 kg^-1 s^-2)

// Structure to represent a celestial body
typedef struct {
    double mass;      // Mass in kilograms
    double positionX; // X position in meters
    double positionY; // Y position in meters
} Body;

// Function to calculate the distance between two bodies
double calculateDistance(Body body1, Body body2) {
    return sqrt(pow(body2.positionX - body1.positionX, 2) + pow(body2.positionY - body1.positionY, 2));
}

// Function to calculate gravitational force between two bodies
double calculateGravitationalForce(Body body1, Body body2) {
    double distance = calculateDistance(body1, body2);
    if (distance == 0) {
        return 0; // Prevent division by zero
    }
    return (G * body1.mass * body2.mass) / (distance * distance);
}

// Function to display the properties of a celestial body
void displayBodyInfo(Body body, const char *name) {
    printf("%s: \n", name);
    printf("Mass: %.2e kg\n", body.mass);
    printf("Position: (%.2f m, %.2f m)\n", body.positionX, body.positionY);
}

int main() {
    Body body1, body2;

    // User input for the first body
    printf("Enter details for Body 1:\n");
    printf("Mass (kg): ");
    scanf("%lf", &body1.mass);
    printf("Position X (m): ");
    scanf("%lf", &body1.positionX);
    printf("Position Y (m): ");
    scanf("%lf", &body1.positionY);

    // User input for the second body
    printf("Enter details for Body 2:\n");
    printf("Mass (kg): ");
    scanf("%lf", &body2.mass);
    printf("Position X (m): ");
    scanf("%lf", &body2.positionX);
    printf("Position Y (m): ");
    scanf("%lf", &body2.positionY);

    // Display information about both bodies
    displayBodyInfo(body1, "Body 1");
    displayBodyInfo(body2, "Body 2");

    // Calculate the gravitational force
    double gravitationalForce = calculateGravitationalForce(body1, body2);
    printf("\nThe gravitational force between Body 1 and Body 2 is: %.2e N\n", gravitationalForce);

    // Calculation of acceleration due to gravity on each body
    if (body1.mass > 0) {
        double accelerationBody1 = gravitationalForce / body1.mass;
        printf("Acceleration on Body 1 due to Body 2: %.2f m/s^2\n", accelerationBody1);
    } else {
        printf("Body 1 has no mass, hence no acceleration can be computed.\n");
    }

    if (body2.mass > 0) {
        double accelerationBody2 = gravitationalForce / body2.mass;
        printf("Acceleration on Body 2 due to Body 1: %.2f m/s^2\n", accelerationBody2);
    } else {
        printf("Body 2 has no mass, hence no acceleration can be computed.\n");
    }

    // Wait for user to close the program
    printf("\nPress ENTER to exit...");
    while (getchar() != '\n'); // Consume trailing newline
    getchar(); // Wait for ENTER

    return 0;
}