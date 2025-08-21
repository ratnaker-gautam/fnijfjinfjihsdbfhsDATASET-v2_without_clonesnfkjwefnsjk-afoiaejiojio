//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define PI 3.14159265358979323846

//function to calculate FFT of input signal
void fft(double x[], int n, int flag) {
    int i, j, k, m, is, js, t;
    double w, wr, wi, wpr, wpi, theta;
    double *v;
    v = (double *)malloc(n * sizeof(double));

    //initialize w
    w = 2 * PI / n;
    wr = cos(w);
    wi = sin(w);
    wpr = -2 * PI / n;

    //initialize v
    for (i = 0; i < n; i++) {
        v[i] = 0;
    }

    //calculate FFT
    for (i = 0; i < n; i++) {
        v[i] = x[i];
    }
    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += m * 2) {
            for (j = 0; j < m; j++) {
                is = i + j;
                js = i + j + m / 2;
                t = v[is];
                v[is] = v[js];
                v[js] = t;
            }
            for (j = 0; j < m; j++) {
                theta = wpr * j * 2 * PI / n;
                w = cos(theta) - 1i * sin(theta);
                t = v[j];
                v[j] = v[j] + w * v[j + m / 2];
                v[j + m / 2] = v[j + m / 2] - w * t;
            }
        }
    }

    //copy results back to x
    for (i = 0; i < n; i++) {
        x[i] = v[i];
    }

    free(v);
}

//main function
int main() {
    int n, i, flag;
    double x[100];

    //initialize signal
    for (i = 0; i < 100; i++) {
        x[i] = 0;
    }
    x[0] = 1;
    x[5] = 1;
    x[10] = 1;
    x[15] = 1;

    //calculate FFT
    n = 16;
    flag = -1;
    fft(x, n, flag);

    //print results
    for (i = 0; i < n; i++) {
        printf("%.2f\t", x[i]);
    }

    return 0;
}