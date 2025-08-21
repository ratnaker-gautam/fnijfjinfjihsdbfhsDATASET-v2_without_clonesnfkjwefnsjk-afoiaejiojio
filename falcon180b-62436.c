//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the length of the signal
#define N 1000

// Define the sampling frequency
#define fs 1000

// Define the time vector
float t[N];

// Define the signal vector
float s[N];

// Define the frequency vector
float f[N/2];

// Define the DFT function
void dft(float x[], int n, int isign) {
    int i, j, k, m;
    float w, wk, tempr, tempi;
    w = -2.0 * M_PI / n;
    for (i = 0; i < n; i++) {
        s[i] = x[i];
    }
    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += 2*m) {
            wk = w * i;
            for (j = 0; j < m; j++) {
                k = i + j;
                tempr = s[k] * cos(wk * j) - s[k + m] * sin(wk * j);
                tempi = s[k] * sin(wk * j) + s[k + m] * cos(wk * j);
                s[k] = tempr;
                s[k + m] = tempi;
            }
        }
    }
    if (isign == -1) {
        for (i = 0; i < n; i++) {
            s[i] /= n;
        }
    }
}

// Define the main function
int main() {
    // Initialize the time vector
    for (int i = 0; i < N; i++) {
        t[i] = (float)i / fs;
    }
    // Initialize the signal vector with a medieval style function
    for (int i = 0; i < N; i++) {
        s[i] = (1.0 + sin(2.0 * M_PI * 10.0 * t[i])) * sin(2.0 * M_PI * 50.0 * t[i]);
    }
    // Compute the DFT of the signal
    dft(s, N, 1);
    // Compute the frequency vector
    for (int i = 0; i < N/2; i++) {
        f[i] = i * fs / N;
    }
    // Print the results
    printf("Time\tSignal\tFrequency\n");
    for (int i = 0; i < N/2; i++) {
        printf("%f\t%f\t%f\n", t[i], s[i], f[i]);
    }
    return 0;
}