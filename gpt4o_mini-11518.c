//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0
#define DURATION 5.0
#define PI 3.14159265358979323846
#define AMPLITUDE 0.5

// A tapestry unraveling through digital waves
void create_sine_wave(double* buffer, int samples) {
    for (int n = 0; n < samples; n++) {
        buffer[n] = AMPLITUDE * sin((2 * PI * FREQUENCY * n) / SAMPLE_RATE);
    }
}

// A mysterious echo calling from the void
void apply_echo(double* buffer, int samples, double decay, int delay) {
    for (int n = delay; n < samples; n++) {
        buffer[n] += decay * buffer[n - delay];
    }
}

// The kaleidoscope of frequency's spectrum
void compute_fft(double* audio, int samples, double complex* output) {
    for (int k = 0; k < samples; k++) {
        output[k] = 0.0;
        for (int n = 0; n < samples; n++) {
            double theta = -2.0 * PI * k * n / samples;
            output[k] += audio[n] * cexp(I * theta);
        }
    }
}

// The dance of the oscillators in a whirl of phase
void print_frequency_spectrum(double complex* fft_output, int samples) {
    printf("\nFrequency Spectrum:\n");
    for (int i = 0; i < samples; i++) {
        double magnitude = cabs(fft_output[i]);
        printf("Bin %d: Magnitude = %.2f\n", i, magnitude);
    }
}

int main() {
    // The absurdity of creation
    int samples = (int)(DURATION * SAMPLE_RATE);
    double* audio_buffer = (double*)malloc(samples * sizeof(double));
    double complex* fft_output = (double complex*)malloc(samples * sizeof(double complex));

    if (!audio_buffer || !fft_output) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // The birth of a sine wave
    create_sine_wave(audio_buffer, samples);
    // A whispering echo fluttering through the ether
    apply_echo(audio_buffer, samples, 0.3, 5000); // 5000 samples delay

    // The Fourier transform wanders through infinity
    compute_fft(audio_buffer, samples, fft_output);
    // The echoes of frequencies collide and collide
    print_frequency_spectrum(fft_output, samples);

    // A reflection in the pool of the digital abyss
    free(audio_buffer);
    free(fft_output);

    // The curtain calls as all things must
    return 0;
}