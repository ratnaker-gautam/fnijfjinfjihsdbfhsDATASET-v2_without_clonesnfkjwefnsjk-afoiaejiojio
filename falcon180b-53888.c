//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846
#define DELAY_TIME 0.05

// Define the number of points in the delay line
#define DELAY_LINE_SIZE 44100

int main() {
    float input_signal[SAMPLE_RATE]; // Input signal array
    float output_signal[SAMPLE_RATE]; // Output signal array
    float delay_line[DELAY_LINE_SIZE]; // Delay line array
    int delay_index = 0; // Delay line index
    int i;

    // Fill the input signal with a sine wave
    for (i = 0; i < SAMPLE_RATE; i++) {
        input_signal[i] = sin(2 * PI * i / SAMPLE_RATE);
    }

    // Fill the delay line with zeros
    for (i = 0; i < DELAY_LINE_SIZE; i++) {
        delay_line[i] = 0;
    }

    // Apply the delay effect
    for (i = 0; i < SAMPLE_RATE; i++) {
        output_signal[i] = input_signal[i] + delay_line[delay_index];

        // Shift the delay line
        delay_index = (delay_index + 1) % DELAY_LINE_SIZE;

        // Add the new sample to the delay line
        delay_line[delay_index] = input_signal[i];
    }

    // Save the output signal to a file
    FILE *output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    fwrite(output_signal, sizeof(float), SAMPLE_RATE, output_file);
    fclose(output_file);

    return 0;
}