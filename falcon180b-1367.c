//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: energetic
#include <stdio.h>

// Define the circuit components
#define R1 1000
#define R2 2000
#define R3 3000
#define C1 0.001
#define C2 0.002
#define C3 0.003

// Define the time step
#define TIME_STEP 0.01

// Define the number of time steps
#define NUM_STEPS 1000

// Define the initial voltage
#define INIT_VOLTAGE 5.0

// Define the input voltage
#define INPUT_VOLTAGE 10.0

// Define the output voltage
#define OUTPUT_VOLTAGE 15.0

// Define the circuit parameters
double R[3] = {R1, R2, R3};
double C[3] = {C1, C2, C3};
double V[3] = {INIT_VOLTAGE, INPUT_VOLTAGE, OUTPUT_VOLTAGE};

// Define the time array
double t[NUM_STEPS];

// Define the voltage array
double v[NUM_STEPS];

// Define the time step array
double dt[NUM_STEPS];

// Define the function to calculate the time step
double calculate_time_step(double t_current, double t_next) {
    return t_next - t_current;
}

// Define the function to calculate the voltage
double calculate_voltage(double v_current, double t_current, double t_next, double dt) {
    double r = R[0] + R[1] + R[2];
    double c = C[0] + C[1] + C[2];
    double i = (V[0] - V[1]) / r;
    double dV = i * dt / c;
    return v_current + dV;
}

int main() {
    // Initialize the time array
    for (int i = 0; i < NUM_STEPS; i++) {
        t[i] = i * TIME_STEP;
    }

    // Initialize the voltage array
    for (int i = 0; i < NUM_STEPS; i++) {
        v[i] = V[0];
    }

    // Calculate the time step
    for (int i = 0; i < NUM_STEPS; i++) {
        dt[i] = calculate_time_step(t[i], t[i + 1]);
    }

    // Calculate the voltage
    for (int i = 0; i < NUM_STEPS; i++) {
        v[i] = calculate_voltage(v[i], t[i], t[i + 1], dt[i]);
    }

    // Print the results
    for (int i = 0; i < NUM_STEPS; i++) {
        printf("%f\t%f\n", t[i], v[i]);
    }

    return 0;
}