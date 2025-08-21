//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

#define N 1024
#define M 1024

int main(int argc, char *argv[]) {
    int i, j;
    double *data, *fft_data;
    fftw_complex *fft_out;
    fftw_plan plan;
    FILE *fp;

    data = (double *) malloc(N * sizeof(double));
    fft_data = (double *) malloc(N * sizeof(double));
    fft_out = (fftw_complex *) fftw_malloc(N * sizeof(fftw_complex));

    for (i = 0; i < N; i++) {
        data[i] = 0.0;
        fft_data[i] = 0.0;
    }

    fp = fopen("love.txt", "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    for (i = 0; i < N; i++) {
        fscanf(fp, "%lf", &data[i]);
    }

    fclose(fp);

    plan = fftw_plan_dft_1d(N, data, fft_out, FFTW_FORWARD, FFTW_MEASURE);
    fftw_execute(plan);

    for (i = 0; i < N; i++) {
        fft_data[i] = cabs(fft_out[i]);
    }

    fp = fopen("love_fft.txt", "w");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    for (i = 0; i < N; i++) {
        fprintf(fp, "%lf\n", fft_data[i]);
    }

    fclose(fp);

    free(data);
    free(fft_data);
    fftw_free(fft_out);
    fftw_destroy_plan(plan);

    return 0;
}