//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a function to generate a sine wave
float sine(float t) {
    return sin(2*M_PI*t);
}

// Define a function to generate a triangle wave
float triangle(float t) {
    return t < 0? -1 : 1;
}

// Define a function to generate a sawtooth wave
float sawtooth(float t) {
    return t < 0? -1 : 1;
}

// Define a function to generate a pulse wave
float pulse(float t) {
    return t < 0.5? 1 : 0;
}

// Define a function to generate a square wave
float square(float t) {
    return t < 0.5? 1 : -1;
}

// Define a function to generate a ramp wave
float ramp(float t) {
    return t < 0? 0 : 1;
}

int main() {
    // Generate a sine wave with a period of 1 second and amplitude of 1
    float sine_wave = sine(1);
    printf("Sine wave: %.4f\n", sine_wave);
    
    // Generate a triangle wave with a period of 1 second and amplitude of 1
    float triangle_wave = triangle(1);
    printf("Triangle wave: %.4f\n", triangle_wave);
    
    // Generate a sawtooth wave with a period of 1 second and amplitude of 1
    float sawtooth_wave = sawtooth(1);
    printf("Sawtooth wave: %.4f\n", sawtooth_wave);
    
    // Generate a pulse wave with a period of 1 second and amplitude of 1
    float pulse_wave = pulse(1);
    printf("Pulse wave: %.4f\n", pulse_wave);
    
    // Generate a square wave with a period of 1 second and amplitude of 1
    float square_wave = square(1);
    printf("Square wave: %.4f\n", square_wave);
    
    // Generate a ramp wave with a period of 1 second and amplitude of 1
    float ramp_wave = ramp(1);
    printf("Ramp wave: %.4f\n", ramp_wave);
    
    return 0;
}