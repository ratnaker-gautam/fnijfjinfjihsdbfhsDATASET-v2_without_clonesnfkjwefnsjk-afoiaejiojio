//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1000
#define PI 3.14159265358979323846

void generate_sine_wave(int size, float frequency, float amplitude, float* wave) {
    int i;
    float x, y;
    for (i = 0; i < size; i++) {
        x = i / (float)size;
        y = amplitude * sin(2 * PI * frequency * x);
        wave[i] = y;
    }
}

void apply_filter(int size, float* wave, float* filter_coefficients, float* filtered_wave) {
    int i, j, k;
    float sum;
    for (i = 0; i < size; i++) {
        sum = 0;
        for (j = 0; j < 5; j++) {
            sum += wave[i - j] * filter_coefficients[j];
        }
        filtered_wave[i] = sum;
    }
}

int main() {
    int size = MAX_SIZE;
    float frequency = 440;
    float amplitude = 1;
    float filter_coefficients[5] = {0.1, 0.2, 0.3, 0.2, 0.1};
    float wave[MAX_SIZE];
    float filtered_wave[MAX_SIZE];

    generate_sine_wave(size, frequency, amplitude, wave);

    apply_filter(size, wave, filter_coefficients, filtered_wave);

    printf("Sine wave:\n");
    for (int i = 0; i < size; i++) {
        printf("%f\n", wave[i]);
    }

    printf("\nFiltered sine wave:\n");
    for (int i = 0; i < size; i++) {
        printf("%f\n", filtered_wave[i]);
    }

    return 0;
}