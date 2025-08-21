//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define Fc 1000
#define Ts 1.0/Fs

double x[N];
double y[N];
double h[N];
double H[N/2];

void generate_sine(double freq, int duration) {
    int i;
    double t = 0.0;

    for(i=0; i<duration*Fs; i++) {
        x[i] = sin(2*PI*freq*t);
        t += Ts;
    }
}

void apply_filter() {
    int i, j;

    for(i=0; i<N; i++) {
        y[i] = 0.0;
        for(j=0; j<N; j++) {
            y[i] += h[j]*x[i-j];
        }
    }
}

void generate_filter(double cutoff) {
    int i;
    double wc = 2*PI*cutoff/Fs;
    double w0 = 2*PI*Fc/Fs;

    for(i=0; i<N/2; i++) {
        double w = wc - (i-N/2)*Ts;
        H[i] = sin(w)/(w*Ts);
    }

    for(i=0; i<N/2; i++) {
        h[i] = H[i];
        h[N-i-1] = H[i];
    }

    for(i=N/2; i<N-N/2; i++) {
        h[i] = 0.0;
    }
}

int main() {
    int i;

    for(i=0; i<N; i++) {
        x[i] = 0.0;
    }

    generate_sine(Fc, 10);

    generate_filter(Fc);

    apply_filter();

    for(i=0; i<N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}