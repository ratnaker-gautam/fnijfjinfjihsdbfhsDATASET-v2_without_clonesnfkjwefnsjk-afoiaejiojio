//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_TIME 100
#define SAMPLE_POINTS 1024

// Define the circuit parameters
double r1 = 100;
double r2 = 220;
double r3 = 50;
double c1 = 1000;
double c2 = 2000;

// Define the voltage source
double vs = 12;

// Define the time vector
double time[SAMPLE_POINTS];

// Define the voltage across the resistor R1
double v_r1[SAMPLE_POINTS];

// Define the voltage across the capacitor C1
double v_c1[SAMPLE_POINTS];

// Define the voltage across the resistor R2
double v_r2[SAMPLE_POINTS];

// Define the voltage across the capacitor C2
double v_c2[SAMPLE_POINTS];

void main()
{
    // Calculate the time vector
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        time[i] = i / SAMPLE_TIME;
    }

    // Calculate the voltage across the resistor R1
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        v_r1[i] = vs * (1 - exp(-r1 / vs * time[i]));
    }

    // Calculate the voltage across the capacitor C1
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        v_c1[i] = vs * exp(-r1 / vs * time[i]) * c1 / (c1 + c2) * (1 - exp(-r2 / vs * time[i]));
    }

    // Calculate the voltage across the resistor R2
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        v_r2[i] = vs * exp(-r1 / vs * time[i]) * c1 / (c1 + c2) * (1 - exp(-r2 / vs * time[i]));
    }

    // Calculate the voltage across the capacitor C2
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        v_c2[i] = vs * exp(-r1 / vs * time[i]) * c1 / (c1 + c2) * (1 - exp(-r2 / vs * time[i])) * c2 / (c1 + c2) * (1 - exp(-r3 / vs * time[i]));
    }

    // Plot the results
    for (int i = 0; i < SAMPLE_POINTS; i++)
    {
        printf("%f, %f, %f, %f, %f\n", time[i], v_r1[i], v_c1[i], v_r2[i], v_c2[i]);
    }
}