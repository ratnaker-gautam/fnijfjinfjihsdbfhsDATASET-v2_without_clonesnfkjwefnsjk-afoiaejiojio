//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIGNAL_LENGTH 1024
#define PI 3.14159265358979323846

typedef struct {
    double samples[MAX_SIGNAL_LENGTH];
    int length;
} Signal;

void knightly_signal_init(Signal *signal, int length);
void knightly_dft(Signal *input, double *real, double *imaginary);
void knightly_print_signal(Signal *signal);
void knightly_print_fft(double *real, double *imaginary, int length);
void knightly_advanced_filter(Signal *signal, double threshold);

int main() {
    Signal audio_signal;
    double real[MAX_SIGNAL_LENGTH] = {0};
    double imaginary[MAX_SIGNAL_LENGTH] = {0};

    // Initialize the signal like a bard crafting a tale
    knightly_signal_init(&audio_signal, 512);
    printf("A knightly signal hath been initialized with %d samples.\n", audio_signal.length);

    // Perform the DFT as a sorcerer casting spells
    knightly_dft(&audio_signal, real, imaginary);
    printf("The DFT hath been performed, revealing the secrets within the signal.\n");

    // Print FFT results for fair maidens and noble lords
    knightly_print_fft(real, imaginary, audio_signal.length);

    // An advanced filtering technique like that of a wise wizard
    knightly_advanced_filter(&audio_signal, 0.5);
    printf("The wise filtering hath been applied, cleansing the signal of its impurities.\n");

    return 0;
}

void knightly_signal_init(Signal *signal, int length) {
    if (length > MAX_SIGNAL_LENGTH) {
        length = MAX_SIGNAL_LENGTH;
    }
    signal->length = length;
    for (int i = 0; i < length; i++) {
        // Create a signal of noble sine waves
        signal->samples[i] = sin(2 * PI * i / length) + 0.5 * sin(4 * PI * i / length);
    }
}

void knightly_dft(Signal *input, double *real, double *imaginary) {
    for (int k = 0; k < input->length; k++) {
        real[k] = 0;
        imaginary[k] = 0;
        for (int n = 0; n < input->length; n++) {
            real[k] += input->samples[n] * cos(2 * PI * k * n / input->length);
            imaginary[k] -= input->samples[n] * sin(2 * PI * k * n / input->length);
        }
    }
}

void knightly_print_signal(Signal *signal) {
    printf("Behold the samples of the noble signal:\n");
    for (int i = 0; i < signal->length; i++) {
        printf("Sample %d: %f\n", i, signal->samples[i]);
    }
}

void knightly_print_fft(double *real, double *imaginary, int length) {
    printf("The results of the fast Fourier Transform hath been unveiled:\n");
    for (int i = 0; i < length; i++) {
        printf("Frequency bin %d: Real: %f, Imaginary: %f\n", i, real[i], imaginary[i]);
    }
}

void knightly_advanced_filter(Signal *signal, double threshold) {
    for (int i = 0; i < signal->length; i++) {
        // Apply filtering akin to a blacksmith forging a pure blade
        if (fabs(signal->samples[i]) < threshold) {
            signal->samples[i] = 0; // Dissenters be cast away!
        }
    }
}