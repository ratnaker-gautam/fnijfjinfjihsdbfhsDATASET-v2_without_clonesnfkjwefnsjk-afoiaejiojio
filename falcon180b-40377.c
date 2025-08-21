//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N];
    double freq, amp, phase;
    int i;

    // Generate a sine wave with frequency 100 Hz and amplitude 1
    freq = 100;
    amp = 1;
    phase = 0;
    for (i = 0; i < N; i++) {
        x[i] = amp * sin(2 * PI * freq * i / N + phase);
    }

    // Apply a low-pass filter with cutoff frequency 50 Hz
    double b[3] = {1, -2, 1};
    double a[3] = {1, -2, 1};
    double y_lp[N];
    for (i = 0; i < N; i++) {
        y_lp[i] = 0;
        for (int k = 0; k < 3; k++) {
            y_lp[i] += b[k] * x[(i - k + N) % N];
        }
    }

    // Apply a high-pass filter with cutoff frequency 50 Hz
    double b_hp[3] = {1, 2, -1};
    double a_hp[3] = {1, -2, 1};
    double y_hp[N];
    for (i = 0; i < N; i++) {
        y_hp[i] = 0;
        for (int k = 0; k < 3; k++) {
            y_hp[i] += b_hp[k] * x[(i - k + N) % N];
        }
    }

    // Plot the original signal and the filtered signals
    FILE *fp;
    fp = fopen("signal.txt", "w");
    for (i = 0; i < N; i++) {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);

    fp = fopen("low_pass.txt", "w");
    for (i = 0; i < N; i++) {
        fprintf(fp, "%f\n", y_lp[i]);
    }
    fclose(fp);

    fp = fopen("high_pass.txt", "w");
    for (i = 0; i < N; i++) {
        fprintf(fp, "%f\n", y_hp[i]);
    }
    fclose(fp);

    return 0;
}