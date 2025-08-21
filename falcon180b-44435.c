//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024
#define fs 44100
#define fc 1000
#define Ts 1/fs
#define T 1/fc
#define k 2*PI*fc*Ts

int main() {
    float t[N];
    float x[N];
    float y[N];
    complex float z[N];
    complex float z_prev[N];
    complex float z_next[N];
    float theta;
    int i;
    FILE *fp;

    // Initialize t array
    for(i=0; i<N; i++) {
        t[i] = (i*Ts);
    }

    // Generate impulse response
    for(i=0; i<N; i++) {
        theta = (2*PI*i*fc*Ts);
        z[i] = cos(theta) + sin(theta)*1i;
    }

    // Apply impulse response to input signal
    for(i=0; i<N; i++) {
        x[i] = 0;
    }
    x[0] = 1;
    for(i=0; i<N; i++) {
        y[i] = 0;
        for(int j=0; j<N; j++) {
            y[i] += z[j]*x[i-j];
        }
    }

    // Save impulse response and input signal to files
    fp = fopen("impulse_response.txt", "w");
    for(i=0; i<N; i++) {
        fprintf(fp, "%f\n", creal(z[i]));
    }
    fclose(fp);

    fp = fopen("input_signal.txt", "w");
    for(i=0; i<N; i++) {
        fprintf(fp, "%f\n", creal(x[i]));
    }
    fclose(fp);

    // Plot impulse response and input signal
    system("gnuplot -p -e \"plot '-' with lines title 'Impulse Response'\"");
    for(i=0; i<N; i++) {
        fprintf(stdout, "%f\n", creal(z[i]));
    }
    fprintf(stdout, "e\n");

    system("gnuplot -p -e \"plot '-' with lines title 'Input Signal'\"");
    for(i=0; i<N; i++) {
        fprintf(stdout, "%f\n", creal(x[i]));
    }
    fprintf(stdout, "e\n");

    return 0;
}