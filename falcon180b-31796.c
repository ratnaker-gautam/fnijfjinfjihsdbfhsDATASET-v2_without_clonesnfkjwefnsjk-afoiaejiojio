//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <math.h>

// Define the sampling frequency and duration of the signal
#define FS 44100
#define DURATION 5

// Define the signal as a function of time
double signal(double t) {
    double x = 440 * sin(2 * M_PI * 440 * t);
    return x;
}

// Define the main function
int main() {
    // Set the sampling frequency and duration of the signal
    double fs = FS;
    double duration = DURATION;

    // Set the number of samples
    int n = fs * duration;

    // Create an array to store the signal
    double x[n];

    // Generate the signal
    for (int i = 0; i < n; i++) {
        x[i] = signal(i / fs);
    }

    // Plot the signal
    plot(x, n);

    // Filter the signal
    double y[n];
    filter(x, y, n);

    // Plot the filtered signal
    plot(y, n);

    return 0;
}

// Define the plot function
void plot(double x[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");
}

// Define the filter function
void filter(double x[], double y[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        y[i] = 0.5 * x[i] + 0.3 * x[i-1] + 0.2 * x[i-2];
    }
}