//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 512 // Number of samples for the FFT
#define PI 3.14159265358979323846

void fft(complex double *input, complex double *output, int n);
void ifft(complex double *input, complex double *output, int n);
void generate_signal(double *signal, int n, double frequency, double sample_rate, double phase);
void apply_window(double *signal, double *window, int n);
void compute_magnitude(complex double *input, double *magnitude, int n);
void plot_signal(double *signal, int n);
void save_to_file(double *signal, int n, const char *filename);

int main() {
    double sample_rate = 1024.0; // Sample rate in Hz
    double frequency = 50.0; // Frequency of the signal in Hz
    double phase = 0.0; // Phase of the signal
    double signal[N];
    complex double fft_result[N];
    double magnitude[N];
    double window[N];
   
    // Generate a sample signal
    generate_signal(signal, N, frequency, sample_rate, phase);
   
    // Apply Hamming window to the signal
    for (int i = 0; i < N; i++) {
        window[i] = 0.54 - 0.46 * cos((2 * PI * i) / (N - 1));
    }
    apply_window(signal, window, N);

    // Perform FFT
    fft(signal, fft_result, N);
   
    // Calculate the magnitude spectrum
    compute_magnitude(fft_result, magnitude, N);
   
    // Save the signal and magnitude to files for further analysis
    save_to_file(signal, N, "signal.txt");
    save_to_file(magnitude, N, "magnitude.txt");
    
    // Placeholder for plotting
    plot_signal(signal, N);
    plot_signal(magnitude, N);

    printf("Processing Complete!\n");
    return 0;
}

void generate_signal(double *signal, int n, double frequency, double sample_rate, double phase) {
    for (int i = 0; i < n; i++) {
        signal[i] = sin((2 * PI * frequency * i) / sample_rate + phase);
    }
}

void apply_window(double *signal, double *window, int n) {
    for (int i = 0; i < n; i++) {
        signal[i] *= window[i]; 
    }
}

void fft(complex double *input, complex double *output, int n) {
    if (n <= 1) {
        output[0] = input[0];
        return;
    }

    complex double even[N / 2], odd[N / 2];
    for (int i = 0; i < n / 2; i++) {
        even[i] = input[i * 2];
        odd[i] = input[i * 2 + 1];
    }

    complex double even_output[N / 2], odd_output[N / 2];
    fft(even, even_output, n / 2);
    fft(odd, odd_output, n / 2);

    for (int k = 0; k < n / 2; k++) {
        complex double t = cexp(-2.0 * I * PI * k / n) * odd_output[k];
        output[k] = even_output[k] + t;
        output[k + n / 2] = even_output[k] - t;
    }
}

void ifft(complex double *input, complex double *output, int n) {
    for (int i = 0; i < n; i++) {
        input[i] = conj(input[i]);
    }

    fft(input, output, n);

    for (int i = 0; i < n; i++) {
        output[i] = conj(output[i]) / n;
    }
}

void compute_magnitude(complex double *input, double *magnitude, int n) {
    for (int i = 0; i < n; i++) {
        magnitude[i] = cabs(input[i]);
    }
}

void plot_signal(double *signal, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d: %.5f\n", i, signal[i]);
    }
}

void save_to_file(double *signal, int n, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < n; i++) {
        fprintf(file, "%.5f\n", signal[i]);
    }
    
    fclose(file);
}