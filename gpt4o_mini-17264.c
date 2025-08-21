//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define SPRING_CONSTANT 10.0 // N/m
#define MASS 1.0 // kg
#define INITIAL_DISPLACEMENT 1.0 // m
#define TIME_STEP 0.1 // seconds
#define TOTAL_TIME 10.0 // seconds
#define WIDTH 50 // Width of the output graph

void print_graph(double position) {
    int index = (int)((position + INITIAL_DISPLACEMENT) / (2 * INITIAL_DISPLACEMENT) * WIDTH);
    index = index < 0 ? 0 : (index > WIDTH ? WIDTH : index);
    
    for (int i = 0; i < WIDTH; i++) {
        if (i == index) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    // Simulation variables
    double position = INITIAL_DISPLACEMENT;
    double velocity = 0.0;
    double time = 0.0;
    
    printf("Simple Harmonic Oscillator Simulation\n");
    printf("Mass: %.2f kg\n", MASS);
    printf("Spring Constant: %.2f N/m\n", SPRING_CONSTANT);
    printf("Initial Displacement: %.2f m\n", INITIAL_DISPLACEMENT);
    printf("Time Step: %.1f s\n", TIME_STEP);
    printf("Total Time: %.1f s\n\n", TOTAL_TIME);

    printf("Graph (Position vs Time):\n");
    
    while (time <= TOTAL_TIME) {
        // Calculate the force, acceleration, and update velocity and position
        double force = -SPRING_CONSTANT * position; // Hooke's Law
        double acceleration = force / MASS; // Newton's 2nd Law
        velocity += acceleration * TIME_STEP; // Update velocity
        position += velocity * TIME_STEP; // Update position

        // Print the graph
        print_graph(position);
        
        // Sleep for a short period to visualize the simulation in real-time
        usleep(100000); // Microseconds
        time += TIME_STEP;
    }
    
    return 0;
}