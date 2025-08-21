//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

void fft(complex double *X, int N) {
    if (N <= 1) return;

    complex double even[N/2], odd[N/2];

    for (int i = 0; i < N/2; i++) {
        even[i] = X[i*2];
        odd[i] = X[i*2 + 1];
    }

    fft(even, N/2);
    fft(odd, N/2);

    for (int k = 0; k < N/2; k++) {
        complex double t = cexp(-I * 2.0 * M_PI * k / N) * odd[k];
        X[k] = even[k] + t;
        X[k + N/2] = even[k] - t;
    }
}

void generate_signal(double frequency, double duration, double *signal) {
    for (int i = 0; i < SAMPLE_RATE * duration; i++) {
        signal[i] = sin(2.0 * M_PI * frequency * ((double)i / SAMPLE_RATE));
    }
}

void save_to_file(const char *filename, double *signal, int num_samples) {
    SF_INFO sfinfo;
    sfinfo.channels = 1;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.format = SF_FORMAT_PCM_16 | SF_FORMAT_WAV;

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file.\n");
        exit(1);
    }
    sf_write_double(outfile, signal, num_samples);
    sf_close(outfile);
}

void print_frequency_magnitudes(complex double *X, int N) {
    printf("Frequency Magnitudes:\n");
    for (int i = 0; i < N; i++) {
        printf("Frequency %d Hz: Magnitude: %f\n", i * SAMPLE_RATE / N, cabs(X[i]));
    }
}

int main() {
    double frequency = 440.0; // A4
    double duration = 5.0;
    int num_samples = SAMPLE_RATE * duration;

    double *signal = (double *)malloc(num_samples * sizeof(double));
    if (signal == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    generate_signal(frequency, duration, signal);
    save_to_file("output.wav", signal, num_samples);

    complex double *X = (complex double *)malloc(BUFFER_SIZE * sizeof(complex double));
    if (X == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(signal);
        return 1;
    }

    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (i < num_samples) {
            X[i] = signal[i];
        } else {
            X[i] = 0.0;
        }
    }

    fft(X, BUFFER_SIZE);
    print_frequency_magnitudes(X, BUFFER_SIZE);

    free(signal);
    free(X);

    return 0;
}