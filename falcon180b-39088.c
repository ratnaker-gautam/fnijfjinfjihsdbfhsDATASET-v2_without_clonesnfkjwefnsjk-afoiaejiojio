//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the number of samples in the signal
#define N 1000

// Define the sampling frequency
#define Fs 44100

// Define the frequency of the sine wave
#define F 440

// Define the duration of the signal in seconds
#define T 5

// Define the time step
#define dt (1.0/Fs)

// Define the duration of the signal in samples
#define T_s (T*Fs)

// Define the number of periods in the signal
#define N_p (T_s/dt)

// Define the amplitude of the sine wave
#define A 0.5

// Define the initial phase of the sine wave
#define phi 0.0

// Define the complex exponential function
#define cexp(x) (cos(x)+I*sin(x))

// Define the function to generate the sine wave
void generate_sine_wave(double* signal) {
    int n;
    for (n=0; n<N; n++) {
        double t = n*dt;
        double phi_n = 2.0*M_PI*F*t;
        signal[n] = A*cexp(I*phi_n);
    }
}

// Define the function to plot the signal
void plot_signal(double* signal) {
    int n;
    for (n=0; n<N; n++) {
        printf("%f ", signal[n]);
    }
    printf("\n");
}

// Define the main function
int main() {
    double* signal;
    signal = (double*) malloc(N*sizeof(double));
    generate_sine_wave(signal);
    plot_signal(signal);
    free(signal);
    return 0;
}