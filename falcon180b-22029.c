//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 100
#define M 100

int main() {
    int i, j, k;
    float x_r[N], x_i[N];
    float y_r[M], y_i[M];
    float h_r[M], h_i[M];
    float y_temp[M];
    float theta = 0;
    float delta_theta = 2 * M_PI / N;
    float w = 2 * M_PI / N;

    // generate signal
    for (i = 0; i < N; i++) {
        x_r[i] = cos(w * i);
        x_i[i] = sin(w * i);
    }

    // generate filter coefficients
    for (i = 0; i < M; i++) {
        theta = 2 * M_PI / M * i;
        h_r[i] = cos(theta);
        h_i[i] = sin(theta);
    }

    // convolution
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            y_temp[j] = 0;
            for (k = 0; k < N; k++) {
                y_temp[j] += x_r[k] * h_r[j - k] - x_i[k] * h_i[j - k];
            }
            y_r[j] = y_temp[j];
            y_i[j] = 0;
        }
        theta += delta_theta;
        for (j = 0; j < M; j++) {
            h_r[j] = h_r[j] * cos(theta) - h_i[j] * sin(theta);
            h_i[j] = h_r[j] * sin(theta) + h_i[j] * cos(theta);
        }
    }

    // print results
    for (i = 0; i < M; i++) {
        printf("y_r[%d] = %f, y_i[%d] = %f\n", i, y_r[i], i, y_i[i]);
    }

    return 0;
}