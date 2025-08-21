//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define LEN 1024
#define SAMP_RATE 44100
#define LEN_SAMP (LEN * SAMP_RATE)

int main() {
    int i, j;
    double x[LEN], y[LEN];
    FILE *input_file, *output_file;
    double *in_buffer, *out_buffer;
    double *fft_buffer;

    input_file = fopen("input.raw", "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    in_buffer = (double*) malloc(LEN_SAMP * sizeof(double));
    out_buffer = (double*) malloc(LEN_SAMP * sizeof(double));
    fft_buffer = (double*) malloc(LEN_SAMP * sizeof(double));

    for (i = 0; i < LEN; i++) {
        fread(in_buffer + i * SAMP_RATE, sizeof(double), SAMP_RATE, input_file);
    }

    for (i = 0; i < LEN; i++) {
        for (j = 0; j < LEN; j++) {
            x[j] = in_buffer[i * LEN + j];
            y[j] = 0.0;
        }

        fft(x, y, LEN);

        for (j = 0; j < LEN; j++) {
            out_buffer[i * LEN + j] = y[j];
        }
    }

    for (i = 0; i < LEN * SAMP_RATE; i++) {
        fwrite(out_buffer + i, sizeof(double), 1, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}

void fft(double x[], double y[], int n) {
    int i, j, k, l, m;
    double theta, w, t;

    theta = 2.0 * PI / n;
    w = -2.0 * PI / n;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            y[j] = 0.0;
        }
        y[i] = 1.0;
        for (l = 1; l < n; l++) {
            for (m = 0; m < n; m++) {
                t = y[m] * cos(w * (i * m + l));
                y[m] = y[m] * cos(w * (i * m - l)) - t;
            }
        }
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            x[j] = x[j] * y[i];
        }
    }
}