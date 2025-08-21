//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_BODIES 8
#define SUN 0

typedef struct {
    char* name;
    double distance; // Distance from the sun
    double angle;    // Current angle in orbit
    double speed;    // Speed of orbit
} Body;

Body solarSystem[NUM_BODIES] = {
    {"Mercury", 57.91, 0.0, 4.74},
    {"Venus", 108.21, 0.0, 3.50},
    {"Earth", 149.60, 0.0, 2.98},
    {"Mars", 227.92, 0.0, 2.41},
    {"Jupiter", 778.57, 0.0, 1.31},
    {"Saturn", 1433.5, 0.0, 0.97},
    {"Uranus", 2872.5, 0.0, 0.68},
    {"Neptune", 4495.1, 0.0, 0.54}
};

void printSolarSystem(int step) {
    // Clear the console and reset colors for better visibility
    printf("\033[H\033[J");
    printf("=== Solar System Simulation (Step: %d) ===\n", step);
    
    for (int i = 0; i < NUM_BODIES; i++) {
        double x = solarSystem[i].distance * cos(solarSystem[i].angle);
        double y = solarSystem[i].distance * sin(solarSystem[i].angle);

        // Print body positions
        printf("%s: \tx: %.2f, \ty: %.2f\n", solarSystem[i].name, x, y);
    }

    // Print Sun
    printf("Sun: \tx: 0.00, \ty: 0.00\n");
    printf("=========================================\n");
    fflush(stdout);
    usleep(500000); // 0.5 seconds delay
}

void updatePositions() {
    for (int i = 0; i < NUM_BODIES; i++) {
        solarSystem[i].angle += (solarSystem[i].speed * M_PI / 180.0); // Convert speed to radians
        if (solarSystem[i].angle >= 2 * M_PI) {
            solarSystem[i].angle -= 2 * M_PI; // Reset angle after a full orbit
        }
    }
}

int main() {
    int steps = 0;

    while (steps < 60) { // Simulate for 60 steps
        printSolarSystem(steps);
        updatePositions();
        steps++;
    }

    printf("Simulation completed!\n");
    return 0;
}