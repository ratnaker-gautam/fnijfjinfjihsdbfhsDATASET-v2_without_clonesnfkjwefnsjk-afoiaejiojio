//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>
#include <unistd.h> // For usleep function

#define PI 3.14159265358979323846
#define MAX_POSITION 20 // Maximum distance to visual display
#define TIME_STEP 0.01 // Time increment (s)
#define TOTAL_TIME 5.0 // Total simulation time (s)
#define SPRING_CONSTANT 1.0 // Spring constant (N/m)
#define MASS 1.0 // Mass (kg)
#define INITIAL_DISPLACEMENT 1.0 // Initial displacement (m)

// Function to compute the position of the mass at time t
double position(double t) {
    // The formula for simple harmonic motion: x(t) = A * cos(ωt + φ)
    // where A is the amplitude, ω is the angular frequency, and φ is the phase angle
    double angular_frequency = sqrt(SPRING_CONSTANT / MASS);
    return INITIAL_DISPLACEMENT * cos(angular_frequency * t);
}

// Function to display the position of the mass
void display_position(double pos) {
    int offset = (int)(pos * MAX_POSITION); // Scale position to display range
    if (offset >= MAX_POSITION) offset = MAX_POSITION - 1;
    if (offset < -MAX_POSITION) offset = -MAX_POSITION;

    // Clear previous line and redraw
    printf("\r");
    for (int i = -MAX_POSITION; i <= MAX_POSITION; i++) {
        if (i == offset) {
            printf("o"); // Display mass at position
        } else {
            printf(" "); // Empty space
        }
    }
    fflush(stdout); // Ensure output gets displayed immediately
}

int main() {
    printf("Simple Harmonic Oscillator Simulation\n");
    printf("Mass: %f kg, Spring Constant: %f N/m, Initial Displacement: %f m\n", 
           MASS, SPRING_CONSTANT, INITIAL_DISPLACEMENT);
    printf("Press Ctrl+C to stop the simulation.\n");

    double time;
    for (time = 0; time <= TOTAL_TIME; time += TIME_STEP) {
        double current_pos = position(time); // Calculate the current position
        display_position(current_pos); // Update display
        usleep(100000); // Sleep for 100 ms for a smoother animation
    }

    printf("\nSimulation complete.\n");
    return 0;
}